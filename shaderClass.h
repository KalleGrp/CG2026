#ifndef SHADERCLASS_H
#define SHADERCLASS_H

#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cerrno>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

std::string get_file_contents(const char* filename);

class Shader
{
public:
	//Reference ID of the Shader Program
	GLuint ID;
	//Constructor that build the Shader Program from 2 different shaders
	Shader(const char* vertexFile, const char* fragmentFile);

	//Activate the shader program
	void Activate();
	//Delete the shader program
	void Delete();
	//Sirve para enviar datos a los shaders, en este caso una matriz 4x4
	void setMat4(const char* name, glm::mat4 matrix);
};
#endif