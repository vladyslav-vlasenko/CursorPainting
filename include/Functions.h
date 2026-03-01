#pragma once
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include<string>
#include<cmath>
#include<stb_image.h>
#include<stb_image_resize.h>
#define __HIDE_SHADER_LOGS__
#include "Shader.h"
#include<glm/glm.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtc/matrix_transform.hpp>
#define RIGHT 0x00000001
#define LEFT 0x00000100
#define DOWN 0x00010000
#define UP 0x01000000
template <typename T> struct vec2
{
	T x, y;
	friend vec2<T> operator+(const vec2<T>& a, const vec2<T>& b)
	{
		vec2<T> res = { a.x + b.x, a.y + b.y };
		return res;
	}
	friend std::ostream& operator<<(std::ostream& out, const vec2<T>& vec)
	{
		out << "{" << vec.x << ", " << vec.y << "}\n";
		return out;
	}
};
struct windowData
{
	vec2<float> cursor_pos;
	int WIDTH, HEIGHT;
	unsigned int flags;
	bool cursorClicked;
};
vec2<float> cursorPos(GLFWwindow* window)
{
	double x, y;
	glfwGetCursorPos(window, &x, &y);
	vec2<float> pos = { (float)x, (float)y };
	return pos;
};
void load_image(std::string filename, unsigned char*& data, int& width, int& height, int& nChannel, GLenum& format)
{
	stbi_set_flip_vertically_on_load(true);
	data = stbi_load(filename.c_str(), &width, &height, &nChannel, NULL);
	if (data == nullptr)
	{
#ifndef NGEBUG
		std::cout << "ERROR::CAN'T_LOAD_IMAGE" << std::endl;
#endif
		return;
	}
	switch (nChannel)
	{
		case 4:
		{
			format = GL_RGBA;
			break;
		}
		case 3:
		{
			format = GL_RGB;
			break;
		}
		case 2:
		{
			format = GL_RG;
			break;
		}
		default:
		{
			format = GL_RED;
			break;
		}
	}
};

void generateTexture(unsigned int& descriptor, unsigned char*& data, int width, int height, GLenum format)
{	
	if (!data)
	{
#ifndef NGEBUG
		std::cout << "ERROR::DIDN'T_LOAD_PICTURE" << std::endl;
#endif
		return;
	}
	glGenTextures(1, &descriptor);
	glBindTexture(GL_TEXTURE_2D, descriptor);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);
}
void mousemove_callback(GLFWwindow* window, double xpos, double ypos)
{
	static double lastX = xpos;
	static double lastY = ypos;
	windowData* winData = (windowData*)glfwGetWindowUserPointer(window);
	double deltaX = xpos - lastX;
	double deltaY = lastY - ypos;
	lastX = xpos;
	lastY = ypos;
	unsigned int flags = winData->flags;
	if ((flags & RIGHT) == 0 && deltaX > 0)
		winData->cursor_pos.x += 2 * (float)deltaX / winData->WIDTH;
	else if ((flags & RIGHT) == RIGHT && deltaX < 0) winData->flags &= ~RIGHT;
	if ((flags & LEFT) == 0 && deltaX < 0)
		winData->cursor_pos.x += 2 * (float)deltaX / winData->WIDTH;
	else if ((flags & LEFT) == LEFT && deltaX > 0) winData->flags &= ~LEFT;
	if ((flags & UP) == 0 && deltaY < 0)
		winData->cursor_pos.y -= 2 * (float)deltaY / winData->HEIGHT;
	else if ((flags & UP) == UP && deltaY > 0) winData->flags &= ~UP;
	if ((flags & DOWN) == 0 && deltaY > 0)
		winData->cursor_pos.y -= 2 * (float)deltaY / winData->HEIGHT;
	else if ((flags & DOWN) == DOWN && deltaY < 0) winData->flags &= ~DOWN;
	if (winData->cursor_pos.x > 0.93f && (winData->flags & RIGHT) == 0) winData->cursor_pos.x = 0.93f;
	if (winData->cursor_pos.x < -0.93f && (winData->flags & LEFT) == 0) winData->cursor_pos.x = -0.93f;
	if (winData->cursor_pos.y > 0.93f && (winData->flags & UP) == 0) winData->cursor_pos.y = 0.93f;
	if (winData->cursor_pos.y < -0.93f && (winData->flags & DOWN) == 0) winData->cursor_pos.y = -0.93f;
};
void mousebutton_callback(GLFWwindow* window, int button, int action, int mods)
{
	windowData* winData = (windowData*)glfwGetWindowUserPointer(window);
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
	{
		winData->cursorClicked = true;
	}
	else
	{
		winData->cursorClicked = false;
	}
}
// cursor class
class circleCursor
{
private:
	GLFWwindow* window;
	unsigned int VAO, VBO, EBO, texture, SSBO, FBO, textureFBO;
	const float vertecis[20] =
	{
		-0.07f, -0.07f, 0.0f,    0.0f, 0.0f,
		-0.07f, 0.07f, 0.0f,     0.0f, 1.0f,
		0.07f, 0.07f, 0.0f,      1.0f, 1.0f,
		0.07f, -0.07f, 0.0f,     1.0f, 0.0f
	};
	const unsigned int indecies[6] = { 0, 1, 2,    0, 2, 3 };
	int index = 0; //Texture index
public:
	//in constructor we create all the buffers, textures
	circleCursor(GLFWwindow* window, std::string img_filename, int width = 0, int height = 0)
	{
		this->window = window;
		windowData* winData = (windowData*)glfwGetWindowUserPointer(window);
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);
		glGenBuffers(1, &EBO);
		glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, 20 * sizeof(float), vertecis, GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), indecies, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), 0);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3*sizeof(float)));
		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
		int initWidth, initHeight, nChannel;
		GLenum format;
		unsigned char* initData;
		load_image(img_filename, initData, initWidth, initHeight, nChannel, format);
		if (width == 0) width = initWidth;
		if (height == 0) height = initHeight;
		generateTexture(texture, initData, initWidth, initHeight, format);
		stbi_image_free(initData);

		glGenBuffers(1, &SSBO);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, SSBO);
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, SSBO);
		glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(unsigned int), nullptr, GL_DYNAMIC_DRAW);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

		glGenTextures(1, &textureFBO);
		glBindTexture(GL_TEXTURE_2D, textureFBO);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, winData->WIDTH, winData->HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		

		glGenFramebuffers(1, &FBO);
		glBindFramebuffer(GL_FRAMEBUFFER, FBO);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureFBO, 0);
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		{
#ifndef NGEBUG
			std::cout << "ERROR::CAN'T_ATTACH_TEXTURE_TO_FRAMEBUFFER" << std::endl;
#endif
			return;
		}
		glBindTexture(GL_TEXTURE_2D, 0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	~circleCursor()
	{
		glDeleteVertexArrays(1, &VAO);
		glDeleteBuffers(1, &VBO);
		glDeleteBuffers(1, &EBO);
		glDeleteTextures(1, &texture);
		glDeleteBuffers(1, &SSBO);
		glDeleteFramebuffers(1, &FBO);
		glDeleteTextures(1, &textureFBO);
	}
	//in function getFlags() we get flags about collisions with window borders
	void getFlags(Shader &cursorShader, unsigned int& computeTex)
	{
		windowData* winData = (windowData*)glfwGetWindowUserPointer(window);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, computeTex);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, SSBO);
		glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(unsigned int), &winData->flags);
		glUseProgram(cursorShader.computeID);
		cursorShader.SetInt("texture", 1, ShaderTYPE::COMPUTE);
		glDispatchCompute((winData->WIDTH+15) / 16, (winData->HEIGHT+15) / 16, 1);
		glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT|GL_BUFFER_UPDATE_BARRIER_BIT);
		glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(unsigned int), &winData->flags);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	}
	//this postprocessing round is organized for control of collisions
	void PostProcessing(Shader& cursorShader)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, FBO);
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		DrawCursor(cursorShader);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		getFlags(cursorShader, textureFBO);

	}
	void DrawCursor(Shader &cursorShader) const
	{
		using namespace glm;
		windowData* winData = (windowData*)glfwGetWindowUserPointer(window);
		mat4 transformCursor = translate(mat4(1.0f), vec3(winData->cursor_pos.x, -winData->cursor_pos.y, 0.0f));
		glBindVertexArray(VAO);
		glActiveTexture(GL_TEXTURE0 + index);
		glBindTexture(GL_TEXTURE_2D, texture);
		cursorShader.use();
		cursorShader.SetMat4("transform", transformCursor);
		cursorShader.SetInt("circle", index);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindTexture(GL_TEXTURE_2D, 0);
		glBindVertexArray(0);
	}
};

class Wall
{
private:
	unsigned int VAO, VBO, EBO, texture;
	float Vertices[20] =
	{
		-1.0f, -1.0f, 0.0f,   0.0f, 0.0f,
		-1.0f, 1.0f, 0.0f,    0.0f, 1.0f,
		1.0f, 1.0f, 0.0f,	  1.0f, 1.0f,
		1.0f, -1.0f, 0.0f,	  1.0f, 0.0f
	};
	unsigned int Elements[6] = { 0, 1, 2,   0, 2, 3 };
public:
	Wall(std::string filename)
	{
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);
		glGenBuffers(1, &EBO);
		glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ARRAY_BUFFER, 20 * sizeof(float), Vertices, GL_STATIC_DRAW);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), Elements, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), 0);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
		unsigned char* img_data;
		int width, height, nChannel;
		GLenum format;
		load_image(filename, img_data, width, height, nChannel, format);
		generateTexture(texture, img_data, width, height, format);
		stbi_image_free(img_data);
	}
	~Wall()
	{
		glDeleteBuffers(1, &EBO);
		glDeleteBuffers(1, &VBO);
		glDeleteVertexArrays(1, &VAO);
		glDeleteTextures(1, &texture);
	}
	void DrawWall(Shader& wallShader)
	{
		glBindVertexArray(VAO);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, texture);
		wallShader.use();
		wallShader.SetInt("Tex", 1);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindTexture(GL_TEXTURE_2D, 0);
		glBindVertexArray(0);
	}
};
