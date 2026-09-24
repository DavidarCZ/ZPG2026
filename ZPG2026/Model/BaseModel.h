#pragma once


//Include GLAD
#include <glad/gl.h>

//Include GLFW
#include <GLFW/glfw3.h>


class BaseModel
{
public:
	virtual ~BaseModel() = default;
	virtual void draw() = 0;

protected:
	GLuint VBO = 0;
	GLuint VAO = 0;
	GLuint EBO = 0;
};

