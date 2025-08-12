#define _CRT_SECURE_NO_WARNINGS
#pragma once

#include <GL/glew.h>

#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "SillyMath.h"

namespace sc
{
	class Shader
	{
	public:
		Shader()
			: ID(0) {}

		Shader CreateShader(const char* vertexPath, const char* fragPath)
		{
			Shader shader;

			// Read shader files
			char* vertexCode = ReadFile(vertexPath);
			char* fragmentCode = ReadFile(fragPath);

			if (!vertexCode || !fragmentCode) {
				free(vertexCode);
				free(fragmentCode);
				return shader;
			}

			// Compile shaders
			GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexCode);
			GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentCode);

			free(vertexCode);
			free(fragmentCode);

			if (!vertexShader || !fragmentShader) {
				return shader;
			}

			// Create Shader program
			shader.ID = glCreateProgram();
			glAttachShader(shader.ID, vertexShader);
			glAttachShader(shader.ID, fragmentShader);
			glLinkProgram(shader.ID);

			// Check linking errors
			GLint success;
			glGetProgramiv(shader.ID, GL_LINK_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetProgramInfoLog(shader.ID, 512, NULL, infoLog);
				fprintf(stderr, "Shader linking error: \n%s\n", infoLog);
				glDeleteProgram(shader.ID);
				shader.ID = 0;
			}

			// Clean up shaders
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);
			return shader;
		}

		void UseShader()
		{
			glUseProgram(ID);
		}

		GLuint GetID() { return ID; }

		// Uniform setters
		void SetMat4(const char* name, scm::Mat4 mat) 
		{
			glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, GL_FALSE, mat.elements);
		}

		void SetVec3(const char* name, scm::Vec3 vec) {
			glUniform3f(glGetUniformLocation(ID, name), vec.x(), vec.y(), vec.z());
		}

		void SetVec4(const char* name, scm::Vec4 vec) {
			glUniform4f(glGetUniformLocation(ID, name), vec.x(), vec.y(), vec.z(), vec.w());
		}

		void SetFloat(const char* name, float value) {
			glUniform1f(glGetUniformLocation(ID, name), value);
		}

		void SetInt(const char* name, int value) {
			glUniform1i(glGetUniformLocation(ID, name), value);
		}

		~Shader()
		{
			glDeleteProgram(ID);
		}

	private:
		GLuint ID;

		static char* ReadFile(const char* path)
		{
			FILE* file = fopen(path, "rb");
			if (!file)
			{
				std::cerr << "Failed to open file: " << path << std::endl;
				return nullptr;
			}

			fseek(file, 0, SEEK_END);
			long size = ftell(file);
			fseek(file, 0, SEEK_SET);

			char* buffer = (char*)malloc(size + 1);
			if (!buffer)
			{
				fclose(file);
				return nullptr;
			}
			
			fread(buffer, 1, size, file);
			buffer[size] = '\0';

			fclose(file);
			return buffer;
		}

		static GLuint CompileShader(GLenum type, const char* source)
		{
			GLuint shader = glCreateShader(type);
			glShaderSource(shader, 1, &source, nullptr);
			glCompileShader(shader);

			// Check compilation errors
			GLint success;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetShaderInfoLog(shader, 512, NULL, infoLog);
				fprintf(stderr, "Shader compilation error (%s) : \n%s\n",
					type == GL_VERTEX_SHADER ? "vertex" : "fragment", infoLog);
				glDeleteShader(shader);
				return 0;
			}

			return shader;
		}
	};
}