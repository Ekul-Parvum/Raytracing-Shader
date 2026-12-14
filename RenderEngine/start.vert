#version 430 core

layout (location = 0) in vec3 aPos; // vertex position. 
// This just says that the attribute bount to index 0 in the VAO
// will be fed the vertex position(which we will read as aPos here). 

out vec2 pos;

void main()
{
    pos = vec2(aPos.x, aPos.y);

    gl_Position = vec4(aPos, 1.0); // pass position directly
    // This just takes the vertices that are in the VAO, and gives them directly to the
    // Fragment Shader. No transforming or anything.
}
