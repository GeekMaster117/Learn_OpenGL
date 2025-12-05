// #include <GLES2/gl2.h> // WebGL functions
#include <glad/glad.h> // OpenGL functions

#include "include/window.hpp"

// #include "include/emscripten_window.hpp" // Emscripten window
#include "include/glfw_window.hpp" // GLFW window

#include "include/gl.hpp" // OpenGL/WebGL helper functions

const char* vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0"
;

const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\0"
;

float vertices[] = {
    -0.5f, -0.5f, 0.0f,
    0.5f, -0.5f, 0.0f,
    0.0f,  0.5f, 0.0f
};

void render()
{
    clearWindow(0.0f, 0.0f, 0.0f, 1.0f);
    drawVertices();
}

void resize(int width, int height)
{
    setViewport(0, 0, width, height);
}

int main() {
    Window* window = new GLFWWindow(800, 600, "Learn OpenGL");
    window -> set_resize_callback(resize);

    unsigned int VBO = bindVertices(vertices, sizeof(vertices));

    unsigned int VAO = bindVertexAttributes(0, 3, GL_FLOAT, 3 * sizeof(float));

    unsigned int shaders[] = {
        compileShader(vertexShaderSource, ShaderType::VERTEX_SHADER),
        compileShader(fragmentShaderSource, ShaderType::FRAGMENT_SHADER)
    };

    unsigned int shaderProgram = createShaderProgram(shaders, 2);

    deleteShader(shaders[0]);
    deleteShader(shaders[1]);

    useShaderProgram(shaderProgram);

    window -> set_main_loop(render);

    return 0;
}