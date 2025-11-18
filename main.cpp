#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

// Window dimensions
const GLuint WIDTH = 1024, HEIGHT = 768;

// Camera
glm::vec3 cameraPos = glm::vec3(0.0f, 1.0f, 5.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

// Mouse
bool firstMouse = true;
float yaw = -90.0f;
float pitch = 0.0f;
float lastX = WIDTH / 2.0f;
float lastY = HEIGHT / 2.0f;

// Timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Function prototypes
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void processInput(GLFWwindow *window);
std::string loadShaderSource(const std::string& filePath);
GLuint compileShader(GLenum type, const std::string& source);
GLuint createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);
void setupRoom(GLuint& VAO, GLuint& VBO);

int main()
{
    // Initialize GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
    // Create window
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "3D Room", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    
    // Set callbacks
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    // Initialize GLEW
    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }
    
    // Configure OpenGL
    glEnable(GL_DEPTH_TEST);
    
    // Create shader program
    GLuint shaderProgram = createShaderProgram("vertex_shader.glsl", "fragment_shader.glsl");
    
    // Set up room geometry
    GLuint VAO, VBO;
    setupRoom(VAO, VBO);
    
    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        // Calculate delta time
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Input
        processInput(window);
        
        // Render
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Use shader program
        glUseProgram(shaderProgram);
        
        // Create transformation matrices
        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
        
        // Pass matrices to shader
        GLuint modelLoc = glGetUniformLocation(shaderProgram, "model");
        GLuint viewLoc = glGetUniformLocation(shaderProgram, "view");
        GLuint projLoc = glGetUniformLocation(shaderProgram, "projection");
        
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
        
        // Draw room
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;
    
    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    
    yaw += xoffset;
    pitch += yoffset;
    
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
    
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
    float cameraSpeed = 2.5f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
}

std::string loadShaderSource(const std::string& filePath)
{
    std::ifstream file(filePath);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

GLuint compileShader(GLenum type, const std::string& source)
{
    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        GLchar infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cout << "Shader compilation failed: " << infoLog << std::endl;
    }
    
    return shader;
}

GLuint createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath)
{
    std::string vertexSource = loadShaderSource(vertexPath);
    std::string fragmentSource = loadShaderSource(fragmentPath);
    
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    
    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLchar infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cout << "Program linking failed: " << infoLog << std::endl;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    return program;
}

void setupRoom(GLuint& VAO, GLuint& VBO)
{
    // Room vertices (6 walls: floor, ceiling, 4 walls)
    float vertices[] = {
        // Floor (y = 0)
        -5.0f, 0.0f, -5.0f,  0.8f, 0.6f, 0.4f,  // Bottom-left
         5.0f, 0.0f, -5.0f,  0.8f, 0.6f, 0.4f,  // Bottom-right
         5.0f, 0.0f,  5.0f,  0.8f, 0.6f, 0.4f,  // Top-right
         5.0f, 0.0f,  5.0f,  0.8f, 0.6f, 0.4f,  // Top-right
        -5.0f, 0.0f,  5.0f,  0.8f, 0.6f, 0.4f,  // Top-left
        -5.0f, 0.0f, -5.0f,  0.8f, 0.6f, 0.4f,  // Bottom-left
        
        // Ceiling (y = 3)
        -5.0f, 3.0f, -5.0f,  0.9f, 0.9f, 0.9f,  // Bottom-left
         5.0f, 3.0f,  5.0f,  0.9f, 0.9f, 0.9f,  // Top-right
         5.0f, 3.0f, -5.0f,  0.9f, 0.9f, 0.9f,  // Bottom-right
        -5.0f, 3.0f,  5.0f,  0.9f, 0.9f, 0.9f,  // Top-left
         5.0f, 3.0f,  5.0f,  0.9f, 0.9f, 0.9f,  // Top-right
        -5.0f, 3.0f, -5.0f,  0.9f, 0.9f, 0.9f,  // Bottom-left
        
        // Front wall (z = 5)
        -5.0f, 0.0f,  5.0f,  0.7f, 0.8f, 0.9f,
         5.0f, 0.0f,  5.0f,  0.7f, 0.8f, 0.9f,
         5.0f, 3.0f,  5.0f,  0.7f, 0.8f, 0.9f,
         5.0f, 3.0f,  5.0f,  0.7f, 0.8f, 0.9f,
        -5.0f, 3.0f,  5.0f,  0.7f, 0.8f, 0.9f,
        -5.0f, 0.0f,  5.0f,  0.7f, 0.8f, 0.9f,
        
        // Back wall (z = -5)
        -5.0f, 0.0f, -5.0f,  0.6f, 0.7f, 0.8f,
         5.0f, 3.0f, -5.0f,  0.6f, 0.7f, 0.8f,
         5.0f, 0.0f, -5.0f,  0.6f, 0.7f, 0.8f,
        -5.0f, 3.0f, -5.0f,  0.6f, 0.7f, 0.8f,
         5.0f, 3.0f, -5.0f,  0.6f, 0.7f, 0.8f,
        -5.0f, 0.0f, -5.0f,  0.6f, 0.7f, 0.8f,
        
        // Left wall (x = -5)
        -5.0f, 0.0f, -5.0f,  0.8f, 0.7f, 0.6f,
        -5.0f, 3.0f,  5.0f,  0.8f, 0.7f, 0.6f,
        -5.0f, 0.0f,  5.0f,  0.8f, 0.7f, 0.6f,
        -5.0f, 3.0f, -5.0f,  0.8f, 0.7f, 0.6f,
        -5.0f, 3.0f,  5.0f,  0.8f, 0.7f, 0.6f,
        -5.0f, 0.0f, -5.0f,  0.8f, 0.7f, 0.6f,
        
        // Right wall (x = 5)
         5.0f, 0.0f, -5.0f,  0.9f, 0.8f, 0.7f,
         5.0f, 0.0f,  5.0f,  0.9f, 0.8f, 0.7f,
         5.0f, 3.0f,  5.0f,  0.9f, 0.8f, 0.7f,
         5.0f, 3.0f,  5.0f,  0.9f, 0.8f, 0.7f,
         5.0f, 3.0f, -5.0f,  0.9f, 0.8f, 0.7f,
         5.0f, 0.0f, -5.0f,  0.9f, 0.8f, 0.7f,
    };
    
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}