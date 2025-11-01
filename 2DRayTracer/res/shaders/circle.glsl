#shader vertex
#version 330 core

layout(location = 0) in vec3 aPos;

// Optional: Uniform for transformations (Model-View-Projection Matrix)
// uniform mat4 mvp; 

void main()
{
    // gl_Position = mvp * vec4(aPos, 1.0);
    gl_Position = vec4(aPos, 1.0); // Simple version without transformations
}


#shader fragment
#version 330 core

out vec4 FragColor;

void main()
{
    FragColor = vec4(1.0, 0.5, 1.0, 1.0); // RGBA color
}