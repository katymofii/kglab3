#include "Texture.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdint>

static uint32_t readU32(const unsigned char* b) {
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static int32_t readI32(const unsigned char* b) {
    return (int32_t)readU32(b);
}

static bool readBMPPixels(const std::string& path, bool flipTopDown, int& outW, int& outH, std::vector<unsigned char>& rgb) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open BMP: " << path << std::endl;
        return false;
    }

    unsigned char header[54];
    file.read(reinterpret_cast<char*>(header), 54);
    if (!file || header[0] != 'B' || header[1] != 'M') {
        std::cerr << "Invalid BMP file: " << path << std::endl;
        return false;
    }

    uint32_t dataOffset = readU32(header + 10);
    int32_t width  = readI32(header + 18);
    int32_t height = readI32(header + 22);
    bool bmpTopDown = (height < 0);
    outW = width;
    outH = std::abs(height);

    int rowPadded = ((outW * 3 + 3) / 4) * 4;
    std::vector<unsigned char> row(rowPadded);
    rgb.resize(outW * outH * 3);

    file.seekg(dataOffset, std::ios::beg);
    for (int y = 0; y < outH; ++y) {
        file.read(reinterpret_cast<char*>(row.data()), rowPadded);
        bool reverseRow = (bmpTopDown != flipTopDown);
        int dstY = reverseRow ? (outH - 1 - y) : y;
        for (int x = 0; x < outW; ++x) {
            int dst = (dstY * outW + x) * 3;
            rgb[dst + 0] = row[x * 3 + 2];
            rgb[dst + 1] = row[x * 3 + 1];
            rgb[dst + 2] = row[x * 3 + 0];
        }
    }
    return true;
}

GLuint Texture::loadBMP(const std::string& path) {
    int w = 0, h = 0;
    std::vector<unsigned char> rgb;
    if (!readBMPPixels(path, false, w, h, rgb)) return 0;

    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return texID;
}

GLuint Texture::loadCubemap(const std::string& folder) {
    const char* faceNames[6] = { "px.bmp", "nx.bmp", "py.bmp", "ny.bmp", "pz.bmp", "nz.bmp" };

    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (int f = 0; f < 6; ++f) {
        int w = 0, h = 0;
        std::vector<unsigned char> rgb;
        if (readBMPPixels(folder + "/" + faceNames[f], true, w, h, rgb)) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + f, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
        }
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    return texID;
}
