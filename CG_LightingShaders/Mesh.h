#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <cmath>

struct Mesh
{
    unsigned int vao = 0;
    unsigned int vbo = 0;
    int vertexCount = 0;

    void draw() const
    {
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }
};

// Качва върховете (по 6 числа: позиция + нормала) във видеокартата
inline Mesh createMesh(const std::vector<float>& data)
{
    Mesh m;
    m.vertexCount = (int)data.size() / 6;
    glGenVertexArrays(1, &m.vao);
    glGenBuffers(1, &m.vbo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    return m;
}
inline Mesh createPlane(float size)
{
    float s = size / 2.0f;
    std::vector<float> d = {
        -s, 0.0f, -s,   0.0f, 1.0f, 0.0f,
         s, 0.0f, -s,   0.0f, 1.0f, 0.0f,
         s, 0.0f,  s,   0.0f, 1.0f, 0.0f,
         s, 0.0f,  s,   0.0f, 1.0f, 0.0f,
        -s, 0.0f,  s,   0.0f, 1.0f, 0.0f,
        -s, 0.0f, -s,   0.0f, 1.0f, 0.0f,
    };
    return createMesh(d);
}
inline Mesh createSphere(float r, int stacks, int slices)
{
    const float PI = 3.14159265f;
    std::vector<float> d;

    auto point = [&](int i, int j)
        {
            float theta = PI * i / stacks;
            float phi = 2.0f * PI * j / slices;
            glm::vec3 n(std::sin(theta) * std::cos(phi),
                std::cos(theta),
                std::sin(theta) * std::sin(phi));
            d.push_back(n.x * r); d.push_back(n.y * r); d.push_back(n.z * r);   // позиция
            d.push_back(n.x);     d.push_back(n.y);     d.push_back(n.z);       // нормала
        };

    for (int i = 0; i < stacks; i++)
        for (int j = 0; j < slices; j++)
        {
            point(i, j);  point(i + 1, j);      point(i + 1, j + 1);
            point(i, j);  point(i + 1, j + 1);  point(i, j + 1);
        }
    return createMesh(d);
}