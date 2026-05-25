#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTex; // Recibe las coordenadas UV (2 floats)

out vec2 texCoord; // Se las envía al Fragment Shader

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    texCoord = aTex; // Pasa las UV directas sin cambios
}