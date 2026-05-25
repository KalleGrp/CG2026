#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
#include "stb_image.h"

#include <vector>
#include <string>
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"



//Vertices coordinates
float h = sqrt(3.0f) / 2.0f;

// Triangulo grande
float vertices[] =
{
	// A                                COLORS
	-0.5f, -h / 3.0f, 0.0f,    0.8f, 0.3f, 0.2f, 
	// B
	0.5f, -h / 3.0f, 0.0f,     0.8f, 0.3f, 0.2f,
	// C
	0.0f,  2 * h / 3.0f, 0.0f, 1.0f, 0.6f, 0.32f,
	// AB midpoint
	0.0f, -h / 3.0f, 0.0f,     0.9f, 0.45f, 0.17f,
	// BC midpoint
	0.25f,  h / 6.0f, 0.0f,    0.9f, 0.45f, 0.17f,
	// CA midpoint
	-0.25f,  h / 6.0f, 0.0f,   0.8f, 0.3f, 0.2f
};

GLuint indices[] =
{
	0, 5, 3, //Lower left triangle
	3, 4, 1, //Lower right triangle
	5, 2, 4 //Upper triangle
};

int main()
{
	//Initialize GLFW
	glfwInit();
	//Set GLFW version to 4.6 and use core profile
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	//Create a window of size 800x800 with title "OpenGL"-creates the window from the system
	GLFWwindow* window = glfwCreateWindow(800, 800, "OpenGL", NULL, NULL);

	//Check if window fails to create
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	//Make the window's context current
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	gladLoadGL();

	//Specify the viewport of OpenGL in the Window
	glViewport(0, 0, 800, 800);

	tinyobj::attrib_t attrib;
	std::vector<tinyobj::shape_t> shapes;
	std::vector<tinyobj::material_t> materials;

	std::string err;

	bool ret = tinyobj::LoadObj(
		&attrib,
		&shapes,
		&materials,
		&err,
		"E:/Programming/OpenGL/x64/Debug/Models/Lowpoly_Notebook_2.obj",
		"E:/Programming/OpenGL/x64/Debug/Models/",
		true
	);

	if (!err.empty())
	{
		std::cout << err << std::endl;
	}

	if (!ret)
	{
		std::cout << "Failed to load OBJ" << std::endl;
	}
	else
	{
		std::cout << "OBJ loaded successfully!" << std::endl;
		
		std::cout << "Cantidad de materiales cargados: " << materials.size() << std::endl;
		if (!materials.empty()) {
			std::cout << "Primer material detectado: " << materials[0].name << std::endl;
		}
		else {
			std::cout << "Cuidado: No se cargo ningun material. Revisa la ruta." << std::endl;
		}
		
	}
	std::vector<float> objVertices;
	std::vector<GLuint> objIndices;

	for (size_t s = 0; s < shapes.size(); s++)
	{
		size_t index_offset = 0;

		for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++)
		{
			int fv = shapes[s].mesh.num_face_vertices[f];

			for (size_t v = 0; v < fv; v++)
			{
				tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];

				// 1. Posiciones del vértice (Igual que antes)
				float vx = attrib.vertices[3 * idx.vertex_index + 0];
				float vy = attrib.vertices[3 * idx.vertex_index + 1];
				float vz = attrib.vertices[3 * idx.vertex_index + 2];

				// 2. Coordenadas de textura (UV)
				float tx = 0.0f;
				float ty = 0.0f;

				// Verificamos si el modelo tiene coordenadas de textura guardadas
				if (idx.texcoord_index >= 0)
				{
					tx = attrib.texcoords[2 * idx.texcoord_index + 0];
					ty = attrib.texcoords[2 * idx.texcoord_index + 1];
				}

				// Guardamos los datos en nuestro vector
				objVertices.push_back(vx);
				objVertices.push_back(vy);
				objVertices.push_back(vz);

				// Guardamos las UVs (reemplazando al antiguo color de materiales)
				objVertices.push_back(tx);
				objVertices.push_back(ty);

				objIndices.push_back(objIndices.size());
			}

			index_offset += fv;
		}
	}

	//Sirve para decirle a OpenGL que haga pruebas de profundidad para no dibujar lo que no se ve
	glEnable(GL_DEPTH_TEST);

	//Generate Shader object using shaders default.vert and default.frag
	Shader shaderProgram("default.vert", "default.frag");

	//Generates Vertex Array Object and binds it
	VAO VAO1;
	VAO1.Bind();

	//Generates Vertex Buffer Object and links it to vertices 
	VBO VBO1(objVertices.data(), objVertices.size() * sizeof(float));
	//Generates Element Buffer Object and links it to indices
	EBO EBO1(objIndices.data(), objIndices.size() * sizeof(GLuint));

	//Links VBO to VAO
	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	//Unbind all to prevent accidentally modifying them
	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();

	// ---- CONFIGURACIÓN Y CARGA DE TEXTURA ----
	int widthImg, heightImg, numColCh;
	// Invierte la textura en el eje Y porque OpenGL lee las imágenes de abajo hacia arriba
	stbi_set_flip_vertically_on_load(true);

	unsigned char* bytes = stbi_load("E:/Programming/OpenGL/x64/Debug/Models/Notebook Low poly_2.PNG", &widthImg, &heightImg, &numColCh, 0);

	GLuint texture;
	glGenTextures(1, &texture);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);

	// Configuración de filtrado (GL_NEAREST es perfecto para conservar el estilo pixelado low-poly)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	if (bytes)
	{
		// Si la imagen tiene canal Alfa (PNG transparente) usa GL_RGBA, si no GL_RGB
		GLenum format = (numColCh == 4) ? GL_RGBA : GL_RGB;
		glTexImage2D(GL_TEXTURE_2D, 0, format, widthImg, heightImg, 0, format, GL_UNSIGNED_BYTE, bytes);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Error: No se pudo cargar el archivo de textura" << std::endl;
	}

	stbi_image_free(bytes); // Liberamos la memoria del CPU ya que la textura está en la GPU
	glBindTexture(GL_TEXTURE_2D, 0); // Desvinculamos
	// ---- FIN DE CONFIGURACIÓN DE TEXTURA ----

	//Main while loop
	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		//Sirve para limpiar el buffer de color y el buffer de profundidad para dibujar la siguiente imagen
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		//Tell OpenGL which Shader Program we want to use
		shaderProgram.Activate();

		float time = glfwGetTime();

		glm::mat4 model1 = glm::mat4(1.0f);
		model1 = glm::translate(model1, glm::vec3(0.0f, -2.0f, 0.0f));

		// Rotación de la cámara
		float radius = 5.0f;
		float camX = sin(time) * radius;
		float camZ = cos(time) * radius;

		glm::mat4 view = glm::lookAt(
			glm::vec3(camX, 0.0f, camZ),   // posición de la cámara
			glm::vec3(0.0f, -1.0f, 0.0f), // hacia dónde mira 
			glm::vec3(0.0f, 1.0f, 0.0f)   // "arriba"
		);

		// Proyección
		glm::mat4 projection = glm::perspective(glm::radians(60.0f), 1.0f, 0.1f, 100.0f);

		// 3. Enviar las matrices al shader (Ahora sí 'view' y 'projection' existen)
		shaderProgram.setMat4("view", view);
		shaderProgram.setMat4("projection", projection);
		shaderProgram.setMat4("model", model1);

		// 4. ACTIVAR Y VINCULAR LA TEXTURA
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture);
		glUniform1i(glGetUniformLocation(shaderProgram.ID, "tex0"), 0);

		// 5. Vincular el VAO y dibujar el modelo
		VAO1.Bind();
		glDrawElements(GL_TRIANGLES, objIndices.size(), GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	//Delete all the objects we've created
	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();
	shaderProgram.Delete();
	//Delete window and terminate GLFW
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}