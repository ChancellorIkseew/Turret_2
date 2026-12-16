#include "texture_2d.hpp"
//
#include "glad/glad.h"
#include <bit>
#include <algorithm>

static constexpr GLsizei calcMipLevels(int width, int height) noexcept {
    const unsigned int maxDim = static_cast<unsigned int>(std::max(width, height));
    return maxDim > 0 ? static_cast<GLsizei>(std::bit_width(maxDim)) : 1;
}

Texture2D::Texture2D(int width, int height, const unsigned char* data) {
    constexpr GLsizei TEXTURES_COUNT = 1;
    glCreateTextures(GL_TEXTURE_2D, TEXTURES_COUNT, &textureID);
    //
    const bool hasMipmaps = false;
    const bool hasAnisotropy = false;
    //
    const GLenum internalFormat = GL_RGBA8;
    const GLenum format = GL_RGBA;
    const GLsizei mipLevels = hasMipmaps ? calcMipLevels(width, height) : 1;
    //
    glTextureStorage2D(textureID, mipLevels, internalFormat, width, height);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    //
    constexpr GLint BASE_MIPMAP_LEVEL = 0;
    constexpr GLint OFFSET_X = 0;
    constexpr GLint OFFSET_Y = 0;
    glTextureSubImage2D(textureID, BASE_MIPMAP_LEVEL, OFFSET_X, OFFSET_Y,
        width, height, format, GL_UNSIGNED_BYTE, data);
    if (hasMipmaps)
        glGenerateTextureMipmap(textureID);
    glTextureParameteri(textureID, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(textureID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(textureID, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(textureID, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);


    GLfloat hwMaxAnisotropy = 1.f;
    glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &hwMaxAnisotropy);
    const GLfloat appliedAnisotropy = std::min(16.f, hwMaxAnisotropy);
    glTextureParameterf(textureID, GL_TEXTURE_MAX_ANISOTROPY, appliedAnisotropy);
}

Texture2D::~Texture2D() {
    glDeleteTextures(1, &textureID);
}
