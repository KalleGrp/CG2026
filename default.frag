#version 460 core
out vec4 FragColor;

in vec2 texCoord; // Recibe las UV desde el Vertex Shader

uniform sampler2D tex0; // Representa la textura (.png) que vinculamos en C++

void main()
{
    // texture() busca qué pixel le toca al modelo según las coordenadas UV
    FragColor = texture(tex0, texCoord); 
}