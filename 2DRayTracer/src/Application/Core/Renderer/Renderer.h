#pragma once

class Renderer
{
public:
	Renderer();
	~Renderer();

	void Init();
	void Shutdown();
private:
	unsigned int m_VertexBuffer;
	
};
