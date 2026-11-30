#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader
{
public:
    unsigned int id = 0;

    Shader(const char* vertexPath, const char* fragmentPath)
    {
        std::string vertexCode = readFile(vertexPath);
        std::string fragmentCode = readFile(fragmentPath);
        unsigned int vs = compile(GL_VERTEX_SHADER, vertexCode, vertexPath);
        unsigned int fs = compile(GL_FRAGMENT_SHADER, fragmentCode, fragmentPath);

        id = glCreateProgram();
        glAttachShader(id, vs);
        glAttachShader(id, fs);
        glLinkProgram(id);

        int ok;
        glGetProgramiv(id, GL_LINK_STATUS, &ok);
        if (!ok)
        {
            char log[1024];
            glGetProgramInfoLog(id, 1024, nullptr, log);
            std::cout << "Link error:\n" << log << std::endl;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
    }

    void use() const { glUseProgram(id); }

    void setMat4(const char* name, const glm::mat4& m) const
    {
        glUniformMatrix4fv(glGetUniformLocation(id, name), 1, GL_FALSE, glm::value_ptr(m));
    }
    void setVec3(const char* name, const glm::vec3& v) const
    {
        glUniform3fv(glGetUniformLocation(id, name), 1, glm::value_ptr(v));
    }
    void setFloat(const char* name, float f) const
    {
        glUniform1f(glGetUniformLocation(id, name), f);
    }

private:
    static std::string readFile(const char* path)
    {
        std::ifstream file(path);
        if (!file)
        {
            std::cout << "Cannot open " << path << std::endl;
            return "";
        }
        std::stringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    static unsigned int compile(GLenum type, const std::string& code, const char* path)
    {
        unsigned int s = glCreateShader(type);
        const char* src = code.c_str();
        glShaderSource(s, 1, &src, nullptr);
        glCompileShader(s);

        int ok;
        glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok)
        {
            char log[1024];
            glGetShaderInfoLog(s, 1024, nullptr, log);
            std::cout << "Compile error in " << path << ":\n" << log << std::endl;
        }
        return s;
    }
};