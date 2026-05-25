#ifndef VAO_CLASS_H
#define VAO_CLASS_H

#include <glad/glad.h>
#include"VBO.h"

class VAO
{
	public:
	//ID reference of the Vertex Array Object
	GLuint ID;
	//Constructor that generates a Vertex Array Object and links it to vertices
	VAO();
	
	//Links a VBO to the VAO using a certain layout
	void LinkAttrib(VBO& VBO, GLuint layout,GLuint numComponents,GLenum type, GLsizeiptr stride, void* offset);
	//Binds Unbinds and deletes the Vertex Array Object
	void Bind();
	void Unbind();
	void Delete();
};

#endif
