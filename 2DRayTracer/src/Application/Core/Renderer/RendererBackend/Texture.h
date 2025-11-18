#pragma once

#include "Application/Core/Renderer/Shaders/Shader.h"

enum class TextureType : GLenum {
	TEX1D = 0x0DE0,
	TEX2D = 0x0DE1,
	TEX3D = 0x806F
};

class Texture
{
public:
	Texture(const std::string& filepath, TextureType type);
	~Texture();

	void Bind() const;
	void Unbind() const;

	void GenMipMaps() const;
	void ActivateTexture(Shader& shader, const std::string&& textureName);
	

	inline unsigned int GetRenderId() const { return m_RendererId; }
	inline unsigned int GetTextureUnit() const { return m_TextureUnit; }
	inline int GetWidth() const { return m_Width; }
	inline int GetHeight() const { return m_Height; }
	inline int GetChannelsInFiles() const { return m_ChannelsInFiles; }
private:
	unsigned int m_RendererId, m_TextureUnit, m_Type;
	int m_Width, m_Height, m_Depth, m_ChannelsInFiles;
	static unsigned int s_TextureUnit;
};

