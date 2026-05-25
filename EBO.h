#ifndef EBO_CLASS_H
#define EBO_CLASS_H

#include <glad/glad.h>	

class EBO
{
	public:
		//Reference ID of the Element Buffer Object
	GLuint ID;
	//Constructor that generates a ELement Buffer Object and links it to vertices
	EBO(GLuint* indices, GLsizeiptr size);
	//Binds Unbinds and deletes the Element Buffer Object
	void Bind();
	void Unbind();
	void Delete();
};

#endif
