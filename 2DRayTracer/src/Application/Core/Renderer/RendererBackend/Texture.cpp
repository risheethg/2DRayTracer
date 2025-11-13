#include "pch.h"
#include "Texture.h"

#include "stb_image.h"

unsigned int Texture::s_TextureUnit = 0x84C0;

Texture::Texture(const std::string& filepath, TextureType type)
	: m_TextureUnit(s_TextureUnit++), m_Type((GLenum)type) {
	glGenTextures(1, &m_RendererId);
	glActiveTexture(m_TextureUnit);	
	glTexParameteri((GLenum)type, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri((GLenum)type, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glBindTexture((GLenum)type, m_RendererId);
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(filepath.c_str(), &m_Width, &m_Height, &m_ChannelsInFiles, 0);
	ASSERT_CORE(data, "Failed to load texture!");
	unsigned int internalFormat = 0;
	unsigned int dataFormat = 0;
	if (m_ChannelsInFiles == 4) {
		internalFormat = GL_RGBA8;
		dataFormat = GL_RGBA;
	} else if (m_ChannelsInFiles == 3) {
		internalFormat = GL_RGB8;
		dataFormat = GL_RGB;
	}
	switch (type) {
		case TextureType::TEX1D: 
			glTexImage1D((GLenum)type, 0, internalFormat, m_Width, 0, dataFormat, GL_UNSIGNED_BYTE, data);
			break;
		case TextureType::TEX2D:
			glTexImage2D((GLenum)type, 0, internalFormat, m_Width, m_Height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
			break;
		case TextureType::TEX3D:
			glTexImage3D((GLenum)type, 0, internalFormat, m_Width, m_Height, m_Width, 0, dataFormat, GL_UNSIGNED_BYTE, data);
			break;
	}
	stbi_image_free(data);
}

Texture::~Texture()
{
	
}

void Texture::Bind() const {
	glActiveTexture((GLenum)m_TextureUnit);
	glBindTexture((GLenum)m_Type, m_RendererId);
}

void Texture::Unbind() const {
	glActiveTexture((GLenum)m_TextureUnit);
	glBindTexture((GLenum)m_Type, 0);
}

void Texture::GenMipMaps() const
{
	glActiveTexture((GLenum)m_TextureUnit);
	glGenerateMipmap((GLenum)m_Type);
}

void Texture::ActivateTexture(Shader& shader, const std::string&& textureName)
{
	shader.Bind();
	shader.SetInt(textureName, m_TextureUnit - 33984);
}


