#include <GL/glew.h>
// #include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <cmath>

// --------------------
// Window
// --------------------
const int WIDTH = 1280;
const int HEIGHT = 720;

// --------------------
// Camera state
// --------------------
glm::vec3 cameraPos   = glm:vec3(0.0f, 0.0f, 8.0f);
glm::vec3 cameraFront = glm:vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp    = glm:vec3(0.0f, 1.0f, 0.0f);

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// --------------------
// Input
// --------------------
void processInput(GLFwindow* window)
{
   float speed = 5.0f * deltaTime;

   if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
      cameraPos += speed * cameraFront;
   if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
      cameraPos -= speed * cameraFront;
   if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
      cameraPos -= gl::normalize(glm::cross(cameraFront, cameraUp)) * speed;
   if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
      cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
}

// --------------------
// Shader helper
// --------------------
GLuint compileShader(const char* src, GLenum type)
{
   GLuint shader = glCreateShader(type);
   glShaderSource(shader, 1, & src, nullptr);
   glCompileShader(shader);
   return shader;
}

// --------------------
// Main
// --------------------
int main()
{
   glfwInit();
   glewExperimental = GL_TRUE;
   glewInit();
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

   gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
   glEnable(GL_DEPTH_TEST);


   // --------------------
   // Simple point geometry
   // --------------------
   float point[] = { 0.0f, 0.0f, 0.0f };

   GLuint VA0, VB0;
   glGenVertexArrays(1, &VA0);
   glGenBuffers(1, &VB0);

   glBindVertexArray(VA0);
   glBindBuffer(GL_ARRAY_BUFFER, VB0);
   glBufferData(GL_ARRAY_BUFFER, sizeof(point), point, GL_STATIC_DRAW);

   glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
   GlEnableVertexAttribArray(0);

   // --------------------
   // Load shaders
   // --------------------
   const char* vsSrc = R"(version 330 core 
         layout (location = 0) in vec3 aPos;
         uniform mat4 MVP;
         void main() {
            gl_Position = MVP * vec4(aPos, 1.0);
            gl_PointSize = 20.0;
         })";
   const char* fsSrc = R"(#version 330 core
         out vec4 FragColor;
         uniform vec3 color;
         void main() {
            FragColor = vec4(color, 1.0);
         })";

   GLuint vs = compileShader(vsSrc, GL_VERTEX_SHADER);
   GLuint fs = compileShader(fsSrc, GL_FRAGMENT_SHADER);

   GLuint shader = glCreateProgram();
   glAttachShader(shader, vs);
   glAttachShader(shader, fs);
   glLinkProgram(shader);

   glDeleteShader(vs);
   glDeleteShader(fs);

   // --------------------
   // Render loop
   // --------------------
   while (!glfwWindowShouldClose(window))
   {
      float current = glfwGetTime();
      deltaTime = current - lastFrame;
      lastFrame = current;

      processInput(window);

      glClearColor(0.02f, 0.02f, 0.05f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      // Camera matrices
      glm::mat4 projection = glm::perspective(
            glm::radians(60.0f),
            (float)WIDTH, / HEIGHT,
            0.1F,
            1000.0f 
            );

      glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

      // --------------------
      // Planet
      // --------------------
      glm::mat4 planetModel = glm::rotate(
            glm::mat4(1.0f),
            current * 0.5f,
            glm::vec3(0, 1, 0)
            );

      glm::mat4 planetMVP = projection * view * planetModel;
      glUniformMatrix4fv(glGetUniformLocation(shader, "MVP"), 1, GL_FALSE, glm::value_ptr(planetMVP));
      glUniform3f(glGetUniformLocation(shader, "color"), 0.2f, 0.6f, 1.0f);
      glDrawArrays(GL_POINTS, 0, 1);

      // --------------------
      // Moon (orbiting planet)
      // --------------------
      float orbitRadius = 3.0f;
      glm::vec3 moonPos(
         cos(current) * orbitRadius,
         0.0f,
         sin(current) * orbitRadius
            );

      glm::mat4 moonModel = glm::translate(glm::mat(1.0f), moonPos);
      glm::mat4 moonMVP = projection* view * moonModel;

      glUniformMatrix4fv(glGetUniformLocation(shader, "MVP"), 1, GL_FALSE, glm::value_ptr(moonMVP));
      glUniform3f(glGetUniformLocation(shader, "color"), 0.8f, 0.8f, 0.8f);
      glDrawArrays(GL_POINTS, 0, 1);

      glfwSwapBuffers(windows);
      glfwPollEvents();
   }

   glwTerminate();
   return 0;
}
