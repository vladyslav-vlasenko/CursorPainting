#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include<cmath>
#include"Functions.h"
#define A ASSETS_PATH
#define S SHADERS_PATH
int WIDTH = 800;
int HEIGHT = 800;
bool cursor_disabled = true;
void procInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
	if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS)
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}
#ifdef NDEBUG
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#endif
int main()
{
	if (!glfwInit())
	{
#ifndef NDEBUG
		std::cout << "ERROR::DIDN'T_INITIALIZE_GLFW" << std::endl;
#endif
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Painting Cursor", NULL, NULL);
	if (!window)
	{
#ifndef NDEBUG
		std::cout << "ERROR::DIDN'T_CREATE_WINDOW" << std::endl;
#endif
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
#ifndef NDEBUG
		std::cout << "ERROR::DIDN'T_GET_FUNCTION_ADDRESSES" << std::endl;
#endif
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, mousemove_callback);
	glfwSetMouseButtonCallback(window, mousebutton_callback);
	glfwShowWindow(window);
	windowData winData;
	winData.HEIGHT = HEIGHT;
	winData.WIDTH = WIDTH;
	winData.cursor_pos.x = 0.0f;
	winData.cursor_pos.y = 0.0f;
	winData.cursorClicked = 0;
	winData.flags = 0;
	glfwSetWindowUserPointer(window, &winData);




	circleCursor cursor(window, A "krug.jpg");
	Shader cursorShader(S "cursor_vertex_shader.vs", S "cursor_fragment_shader.fs");
	cursorShader.createComputeShader(S "cursor_compute_shader.cs");

	Wall wall(A "Van.png");
	Shader wallShader(S "wall_vertex_shader.vs", S "wall_fragment_shader.fs");
	glEnable(GL_STENCIL_TEST);
	while (!glfwWindowShouldClose(window))
	{
		
		procInput(window);
		cursor.PostProcessing(cursorShader);
		glClearColor(0.2f, 0.5f, 0.8f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glStencilFunc(GL_ALWAYS, 1, 0xFF);
		glStencilMask(0xFF);
		if (!winData.cursorClicked)
		{
			glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
		}
		else
		{
			glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
		}
		cursor.DrawCursor(cursorShader);
		
		glStencilMask(0x00);
		glStencilFunc(GL_EQUAL, 1, 0xFF);
		wall.DrawWall(wallShader);
		cursor.DrawCursor(cursorShader);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}