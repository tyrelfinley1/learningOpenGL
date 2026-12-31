#include "shader.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cstddef>
#include <iostream>
#include <ostream>
#include <math.h>
#include "stb_image.h"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void process_input(GLFWwindow *window);
void setup_glfw();
int verify_setup(GLFWwindow *window);
unsigned int createVBO(float vertices[], std::size_t size);
unsigned int createEBO(unsigned int indices[], std::size_t size);

int main() {
  setup_glfw();

  GLFWwindow *window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
  if (verify_setup(window) != 0) {
      return -1;
  }
    
  Shader newShader("../shaders/myVertex.vert", "../shaders/myFragment.frag");

  unsigned int texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  int width, height, nrChannels;
  unsigned char *data = stbi_load("../textures/container.jpg", &width, &height, &nrChannels, 0);
  
  if(data){
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    std::cout << "Failed to load texture" << std::endl;
  }
  
  stbi_image_free(data);
  glBindTexture(GL_TEXTURE_2D, 0);

  float vertices[] = {
  // -Position             -Color               -Texture
      0.0f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,    0.5f, 1.0f,
      0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,    1.0f, 0.0f,
     -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,    0.0f, 1.0f
  };

  unsigned int VAO; // storage for the ID of the VAO we want to create
  glGenVertexArrays(1, &VAO); // Creates the VAO and stores the ID at the given variable
  glBindVertexArray(VAO);

  unsigned int VBO = createVBO(vertices, sizeof(vertices));

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
  glEnableVertexAttribArray(2);

  glBindVertexArray(0);

  while (!glfwWindowShouldClose(window)) {
    process_input(window);

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    newShader.use();
 
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(VAO);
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
