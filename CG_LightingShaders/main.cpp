#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"
#include "Camera.h"
#include "Mesh.h"
#include <cstdio>


float cubeVertices[] = {
    // задна стена (нормала 0, 0, -1)
    -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
    // предна стена (0, 0, 1)
    -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
    // лява стена (-1, 0, 0)
    -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,
    // дясна стена (1, 0, 0)
     0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,
     // долна стена (0, -1, 0)
     -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,
      0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,
      0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,
      0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,
     -0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,
     -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,
     // горна стена (0, 1, 0)
     -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,
      0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,
      0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,
      0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,
     -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,
     -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,
};

Camera camera(glm::vec3(0.0f, 1.5f, 4.0f), -90.0f, -20.0f);
double lastX = 0.0, lastY = 0.0;

// ---------- Светлини ----------
glm::vec3 sunDirection(-0.4f, -1.0f, -0.3f);
glm::vec3 sunColor(0.6f, 0.6f, 0.55f);
glm::vec3 lampPosition(1.5f, 1.2f, 1.5f);
glm::vec3 lampColor(1.0f, 0.85f, 0.6f);

// ---------- Модели на осветяване ----------
const char* modelNames[5] = { "Lambert", "Phong", "Blinn-Phong", "Toon", "PBR (GGX)" };
int leftModel = 0;
int rightModel = 4;
bool splitScreen = false;
bool metallic = false;

// ---------- Измерване на скоростта ----------
bool benchmarkRunning = false;
int benchmarkModel = 0;
int benchmarkFrame = 0;
double benchmarkSum = 0.0;
double benchmarkResults[5];
const int BENCHMARK_FRAMES = 200;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS)
        return;

    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_5)
    {
        int index = key - GLFW_KEY_1;
        if (mods & GLFW_MOD_SHIFT)
            rightModel = index;
        else
            leftModel = index;
    }
    if (key == GLFW_KEY_TAB)
        splitScreen = !splitScreen;
    if (key == GLFW_KEY_M)
        metallic = !metallic;
    if (key == GLFW_KEY_B && !benchmarkRunning)
    {
        benchmarkRunning = true;
        benchmarkModel = 0;
        benchmarkFrame = 0;
        benchmarkSum = 0.0;
        std::cout << "Benchmark started..." << std::endl;
    }
}

void processInput(GLFWwindow* window, float dt)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float forward = 0.0f, right = 0.0f, up = 0.0f;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) forward += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) forward -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) right += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) right -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) up += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) up -= 1.0f;
    camera.move(forward, right, up, dt);

    float lampSpeed = 2.0f * dt;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)      lampPosition.x -= lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)     lampPosition.x += lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)        lampPosition.z -= lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)      lampPosition.z += lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_PAGE_UP) == GLFW_PRESS)   lampPosition.y += lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS) lampPosition.y -= lampSpeed;
}

void processMouse(GLFWwindow* window)
{
    double x, y;
    glfwGetCursorPos(window, &x, &y);
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
        camera.rotate((float)(x - lastX), (float)(y - lastY));
    lastX = x;
    lastY = y;
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Lighting Shaders", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetKeyCallback(window, key_callback);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;

    glEnable(GL_DEPTH_TEST);

    Shader lambert("lit.vert", "lambert.frag");
    Shader phong("lit.vert", "phong.frag");
    Shader blinn("lit.vert", "blinn.frag");
    Shader toon("lit.vert", "toon.frag");
    Shader pbr("lit.vert", "pbr.frag");
    Shader solid("solid.vert", "solid.frag");
    Shader* lit[5] = { &lambert, &phong, &blinn, &toon, &pbr };

    Mesh cube = createMesh(std::vector<float>(cubeVertices, cubeVertices + sizeof(cubeVertices) / sizeof(float)));
    Mesh ground = createPlane(20.0f);
    Mesh sphere = createSphere(0.5f, 32, 64);

    unsigned int timerQuery;
    glGenQueries(1, &timerQuery);

    // Рисува цялата сцена с един модел на осветяване (m = 0..4)
    auto drawScene = [&](int m, const glm::mat4& proj, const glm::mat4& view)
        {
            Shader& s = *lit[m];
            bool outlines = (m == 3);

            s.use();
            s.setMat4("uProj", proj);
            s.setMat4("uView", view);
            s.setVec3("uViewPos", camera.position);
            s.setVec3("uDirLight.direction", sunDirection);
            s.setVec3("uDirLight.color", sunColor);
            s.setVec3("uPointLight.position", lampPosition);
            s.setVec3("uPointLight.color", lampColor);
            s.setFloat("uMetallic", metallic ? 1.0f : 0.0f);

            if (outlines)
            {
                glEnable(GL_STENCIL_TEST);
                glStencilFunc(GL_ALWAYS, 1, 0xFF);
                glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
                glStencilMask(0x00);
            }

            // под: сив и матов
            s.setVec3("uAlbedo", glm::vec3(0.5f));
            s.setFloat("uShininess", 8.0f);
            s.setFloat("uRoughness", 0.9f);
            s.setMat4("uModel", glm::mat4(1.0f));
            ground.draw();

            if (outlines)
                glStencilMask(0xFF);

            // куб: син
            glm::mat4 cubeModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, 0.0f));
            s.setVec3("uAlbedo", glm::vec3(0.2f, 0.4f, 0.9f));
            s.setFloat("uShininess", 32.0f);
            s.setFloat("uRoughness", 0.4f);
            s.setMat4("uModel", cubeModel);
            cube.draw();

            // сфери: от най-гладката (вляво) до най-грапавата (вдясно)
            glm::mat4 sphereModels[5];
            for (int i = 0; i < 5; i++)
            {
                if (i == 2)
                    continue;
                sphereModels[i] = glm::translate(glm::mat4(1.0f), glm::vec3(-2.4f + i * 1.2f, 0.5f, 0.0f));
                s.setVec3("uAlbedo", glm::vec3(0.9f, 0.25f, 0.2f));
                s.setFloat("uShininess", 256.0f / (float)(1 << i));
                s.setFloat("uRoughness", 0.1f + i * 0.2f);
                s.setMat4("uModel", sphereModels[i]);
                sphere.draw();
            }

            // контури (само при Toon)
            if (outlines)
            {
                glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
                glStencilMask(0x00);
                solid.use();
                solid.setMat4("uProj", proj);
                solid.setMat4("uView", view);
                solid.setVec3("uColor", glm::vec3(0.0f));
                solid.setMat4("uModel", glm::scale(cubeModel, glm::vec3(1.06f)));
                cube.draw();
                for (int i = 0; i < 5; i++)
                {
                    if (i == 2)
                        continue;

                    solid.setMat4("uModel", glm::scale(sphereModels[i], glm::vec3(1.06f)));
                    sphere.draw();
                }
                glStencilMask(0xFF);
                glDisable(GL_STENCIL_TEST);
            }

            // крушката: малко светло кубче
            solid.use();
            solid.setMat4("uProj", proj);
            solid.setMat4("uView", view);
            solid.setVec3("uColor", lampColor);
            glm::mat4 lampModel = glm::translate(glm::mat4(1.0f), lampPosition);
            solid.setMat4("uModel", glm::scale(lampModel, glm::vec3(0.15f)));
            cube.draw();
        };

    float lastTime = (float)glfwGetTime();

    float titleTimer = 0.0f;
    double gpuTimeSum = 0.0;
    int gpuTimeFrames = 0;

    while (!glfwWindowShouldClose(window))
    {
        float now = (float)glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        processInput(window, dt);
        processMouse(window);

        glClearColor(0.1f, 0.12f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        if (h == 0) h = 1;
        glm::mat4 view = camera.viewMatrix();

        glBeginQuery(GL_TIME_ELAPSED, timerQuery);
        if (benchmarkRunning)
        {
            glViewport(0, 0, w, h);
            glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)w / h, 0.1f, 100.0f);
            drawScene(benchmarkModel, proj, view);
        }
        else if (splitScreen)
        {
            int half = w / 2;
            glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)half / h, 0.1f, 100.0f);
            glViewport(0, 0, half, h);
            drawScene(leftModel, proj, view);
            glViewport(half, 0, w - half, h);
            drawScene(rightModel, proj, view);
        }
        else
        {
            glViewport(0, 0, w, h);
            glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)w / h, 0.1f, 100.0f);
            drawScene(leftModel, proj, view);
        }
        glEndQuery(GL_TIME_ELAPSED);

        GLuint64 nanoseconds = 0;
        glGetQueryObjectui64v(timerQuery, GL_QUERY_RESULT, &nanoseconds);
        double ms = nanoseconds / 1000000.0;

        if (benchmarkRunning)
        {
            benchmarkSum += ms;
            benchmarkFrame++;
            if (benchmarkFrame == BENCHMARK_FRAMES)
            {
                benchmarkResults[benchmarkModel] = benchmarkSum / BENCHMARK_FRAMES;
                benchmarkModel++;
                benchmarkFrame = 0;
                benchmarkSum = 0.0;
                if (benchmarkModel == 5)
                {
                    benchmarkRunning = false;
                    std::cout << "\nModel            GPU time (ms)" << std::endl;
                    for (int i = 0; i < 5; i++)
                        printf("%-16s %.4f\n", modelNames[i], benchmarkResults[i]);
                }
            }
        }

        gpuTimeSum += ms;
        gpuTimeFrames++;
        titleTimer += dt;
        if (titleTimer > 0.5f)
        {
            char title[200];
            double avg = gpuTimeSum / gpuTimeFrames;
            if (benchmarkRunning)
                snprintf(title, sizeof(title), "Lighting Shaders | Measuring %s...", modelNames[benchmarkModel]);
            else if (splitScreen)
                snprintf(title, sizeof(title), "Lighting Shaders | %s | %s | %.3f ms", modelNames[leftModel], modelNames[rightModel], avg);
            else
                snprintf(title, sizeof(title), "Lighting Shaders | %s | %.3f ms", modelNames[leftModel], avg);
            glfwSetWindowTitle(window, title);
            titleTimer = 0.0f;
            gpuTimeSum = 0.0;
            gpuTimeFrames = 0;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}