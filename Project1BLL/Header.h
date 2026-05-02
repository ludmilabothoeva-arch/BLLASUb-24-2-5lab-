#pragma once
#include <GL/glew.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
//различные типы данных
#include "glm/gtc/type_ptr.hpp"
using namespace std;

class SimpleShader {
private:
	GLuint programID;
    string readFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "ERROR: Cannot open file " << filename << endl;
            return "";
        }
        stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    GLuint compileShader(const string& source, GLenum type) {
        GLuint shader = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        // Проверка компиляции
        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            cerr << "Shader compilation error: " << infoLog << endl;
        }
        return shader;
    }

public:
    bool loadFromFiles(const string& vertexPath, const string& fragmentPath) {
        string vertexSource = readFile(vertexPath);
        string fragmentSource = readFile(fragmentPath);

        if (vertexSource.empty() || fragmentSource.empty()){
            return false;
        }

        GLuint vertexShader = compileShader(vertexSource, GL_VERTEX_SHADER);
        GLuint fragmentShader = compileShader(fragmentSource, GL_FRAGMENT_SHADER);
        
        programID = glCreateProgram();
        glAttachShader(programID, vertexShader);
        glAttachShader(programID, fragmentShader);
        glLinkProgram(programID);

        // Проверка линковки
        GLint success;
        glGetProgramiv(programID, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetProgramInfoLog(programID, 512, nullptr, infoLog);
            cerr << "Linking error: " << infoLog << endl;
            return false;
        }
        //fuck
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return true;
    }

    void use() {
        glUseProgram(programID);
    }

    // Универсальный метод для uniform (в одну строку)
    void setUniform(const string& name, float v0, float v1, float v2, float v3) {
        GLint location = glGetUniformLocation(programID, name.c_str());
        glUniform4f(location, v0, v1, v2, v3);
    }

    // Перегрузка для других типов (по необходимости)
    void setUniform(const std::string& name, float value) {
        GLint location = glGetUniformLocation(programID, name.c_str());
        glUniform1f(location, value);
    }

    void setUniform(const std::string& name, const glm::mat4& matrix) {
        GLint location = glGetUniformLocation(programID, name.c_str());
        glUniformMatrix4fv(location, 1, GL_FALSE, &matrix[0][0]);
    }
};