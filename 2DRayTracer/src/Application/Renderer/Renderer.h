#pragma once

class Renderer
{
public:
	Renderer();
	~Renderer();

	void Init();
	void Shutdown();

	void Clear();
	void Poll();
private:
	unsigned int m_VertexBuffer;
	
	GLFWwindow* m_Window;
};
