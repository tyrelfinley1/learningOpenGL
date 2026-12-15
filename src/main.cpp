#include "Shader.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cstddef>
#include <iostream>
#include <ostream>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void process_input(GLFWwindow *window);
void setup_glfw();
int verify_setup(GLFWwindow *window);
unsigned int createVBO(float vertices[], std::size_t size);
unsigned int createEBO(unsigned int indices[], std::size_t size);
unsigned int createShaderProgram(const char* vertexAddress, const char* fragmentAddress);
void checkShader(unsigned int shader, bool isProgram);

const char *vertexShaderSource =
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSource =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\n\0";

const char *fragmentShaderSource2 =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(0.7f, 0.5f, 0.2f, 1.0f);\n"
    "}\n\0";


int main() {
   setup_glfw();

   GLFWwindow *window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
   if (verify_setup(window) != 0) {
      return -1;
   }
    
   unsigned int shaderProgram = createShaderProgram(vertexShaderSource, fragmentShaderSource);
   unsigned int shaderProgram2 = createShaderProgram(vertexShaderSource, fragmentShaderSource2);

   float vertices[] = {
         0.5f,  0.5f, 0.0f,  // top right
         0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f,  // bottom left
        -0.5f,  0.5f, 0.0f   // top left 
    };

    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,  // first Triangle
        1, 2, 3   // second Triangle
    };

    float vertices1[] = {
    0.0f, -0.25f, 0.0f,
    0.5f, -0.25f, 0.0f,
    0.25f, 0.25, 0.0f,
  };

  float vertices2[] = {
    0.0f, -0.25f, 0.0f,
    -0.5f, -0.25f, 0.0f,
    -0.25f, 0.25f, 0.0f
  };

  unsigned int VAO; // storage for the ID of the VAO we want to create
  glGenVertexArrays(1, &VAO); // Creates the VAO and stores the ID at the given variable
  glBindVertexArray(VAO);

  unsigned int VBO = createVBO(vertices, sizeof(vertices));
  unsigned int EBO = createEBO(indices, sizeof(vertices));

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);

  unsigned int VAO1;
  glGenVertexArrays(1, &VAO1);
  glBindVertexArray(VAO1);

  unsigned int VBO1 = createVBO(vertices1, sizeof(vertices1));

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);

  unsigned int VAO2;
  glGenVertexArrays(1, &VAO2);
  glBindVertexArray(VAO2);

  unsigned int VBO2 = createVBO(vertices2, sizeof(vertices2));

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);

  while (!glfwWindowShouldClose(window)) {
    process_input(window);

    glClearColor(0.2f, 0.0f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO1);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glUseProgram(shaderProgram2);
    glBindVertexArray(VAO2);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  return 0;
}

void setup_glfw() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

void checkShader(unsigned int shader, bool isProgram) {
  int success;
  char info_log[512];

  if (isProgram) {
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramInfoLog(shader, 512, NULL, info_log);
      std::cout << "Error linking shader program\n" << info_log << std::endl;
    }

  } else {
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderInfoLog(shader, 512, NULL, info_log);
      std::cout << "Error vertex shader failed to compile\n" << info_log << std::endl;
    }
  }
}

unsigned int createShaderProgram(const char* vertexAddress, const char* fragmentAddress) {
  unsigned int vertex_shader;
  vertex_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex_shader, 1, &vertexAddress, NULL);
  glCompileShader(vertex_shader);

  unsigned int fragment_shader;
  fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment_shader, 1, &fragmentAddress, NULL);
  glCompileShader(fragment_shader);

  checkShader(vertex_shader, false);
  checkShader(fragment_shader, false);

  unsigned int shader_program;
  shader_program = glCreateProgram();

  glAttachShader(shader_program, vertex_shader);

  glAttachShader(shader_program, fragment_shader);
  glLinkProgram(shader_program);

  checkShader(shader_program, true);

  glDeleteShader(vertex_shader);
  glDeleteShader(fragment_shader);

  return shader_program;
}

unsigned int createVBO(float vertices[], std::size_t size) {
  unsigned int VBO; // storage for the ID of the VBO we want to create
  glGenBuffers(1,&VBO); // creates the VBO and stores the ID at the given variable
  
  glBindBuffer(GL_ARRAY_BUFFER, VBO); // Binds our newly created buffer to the
  glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW); // copies the data into the buffer specified.

  return VBO;
}

unsigned int createEBO(unsigned int indices[], std::size_t size) {
  unsigned int EBO;
  glGenBuffers(1, &EBO);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW);

  return EBO;

}

int verify_setup(GLFWwindow *window) {
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  glewExperimental = GL_TRUE;
  if (glewInit() != GLEW_OK) {
    std::cout << "Failed to initialize GLEW" << std::endl;
    return -1;
  };

  glViewport(0, 0, 800, 600);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}

void process_input(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}
