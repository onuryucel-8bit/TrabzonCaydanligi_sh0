#include "Texture.h"

Texture::Texture()
{
    
}

void Texture::generate()
{
    glad_glGenTextures(1, &m_id);
}

void Texture::bind(GLint slot)
{
    glad_glActiveTexture(GL_TEXTURE0 + slot);
    glad_glBindTexture(GL_TEXTURE_2D, m_id);
}

void Texture::loadTexture(std::string path, TextureFilter minFilter, TextureFilter maxFilter)
{
    path = cmake_PROJECT_KAPLAMALAR + path;
    
    glad_glBindTexture(GL_TEXTURE_2D, m_id);
    // set the texture wrapping parameters
    glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(minFilter));
    glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(maxFilter));

    glad_glBindTexture(GL_TEXTURE_2D, m_id);

    stbi_set_flip_vertically_on_load(true);
    //resmi yukle
    int width, height, nrChannels;
    uint8_t* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);

    if (data == nullptr)
    {
        spdlog::error("Kaplama yolu hatali veya boyle bir dosya YOK! {}", path);
        return;
    }

    /*
    -
    -mipmap seviyesi
    -kaplama formati
    -kaplama genisligi
    -kaplama yuksekligi
    -0
    -format
    -kaplama veri tipi
    -veri
    */
    GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;

    glad_glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glad_glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}