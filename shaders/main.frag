#version 330 core
out vec4 FragColor;

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;
in vec4 vLightSpacePos;

uniform sampler2D uDiffuseTex;
uniform sampler2D uShadowMap;
uniform vec3 uViewPos;
uniform vec3 uDollarPos;
uniform vec3 uNvidiaPos;
uniform vec3 uDeepSeekPos;
uniform int uIsEmissive;

float calcShadow(vec4 lightSpacePos, vec3 normal, vec3 lightDir) {
    vec3 projCoords = lightSpacePos.xyz / lightSpacePos.w;
    projCoords = projCoords * 0.5 + 0.5;
    if (projCoords.z > 1.0) return 0.0;

    float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.001);
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(uShadowMap, 0);
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            float pcfDepth = texture(uShadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += (projCoords.z - bias > pcfDepth) ? 1.0 : 0.0;
        }
    }
    return shadow / 9.0;
}

vec3 calcPointLight(vec3 lightPos, vec3 lightColor, float intensity, vec3 norm, vec3 viewDir, vec3 texColor, float shadow) {
    vec3 toLight = lightPos - vWorldPos;
    float dist = length(toLight);
    if (dist < 0.001) return vec3(0.0);

    vec3 lightDir = toLight / dist;
    float attenuation = intensity / (1.0 + 0.010 * dist + 0.0006 * dist * dist);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 40.0);

    vec3 ambient  = 0.06 * lightColor * texColor;
    vec3 diffuse  = diff * lightColor * texColor;
    vec3 specular = 0.55 * spec * lightColor;

    return (ambient + (1.0 - shadow) * (diffuse + specular)) * attenuation;
}

void main() {
    vec3 texColor = texture(uDiffuseTex, vUV).rgb;
    vec3 norm = normalize(vNormal);
    vec3 viewDir = normalize(uViewPos - vWorldPos);
    float rim = pow(1.0 - max(dot(norm, viewDir), 0.0), 2.8);

    if (uIsEmissive == 1) {
        float selfShade = 0.78 + 0.28 * max(dot(norm, normalize(vec3(0.4, 0.8, 0.5))), 0.0);
        FragColor = vec4(texColor * selfShade * 1.25 + texColor * rim * 0.45, 1.0);
        return;
    }

    vec3 dollarLight = calcPointLight(uDollarPos, vec3(1.0, 0.88, 0.58), 2.1, norm, viewDir, texColor, 0.0);

    vec3 nvidiaLight = calcPointLight(uNvidiaPos, vec3(0.48, 0.95, 0.16), 1.7, norm, viewDir, texColor, 0.0);

    vec3 deepDir = normalize(uDeepSeekPos - vWorldPos);
    float shadow = calcShadow(vLightSpacePos, norm, deepDir);
    vec3 deepLight = calcPointLight(uDeepSeekPos, vec3(0.35, 0.80, 1.0), 2.2, norm, viewDir, texColor, shadow);

    vec3 fillLight = 0.28 * texColor + 0.25 * rim * (texColor + vec3(0.25));

    FragColor = vec4(dollarLight + nvidiaLight + deepLight + fillLight, 1.0);
}
