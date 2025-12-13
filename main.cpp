#include "window/window.hpp"

// #include "window/backends/emscripten_window.hpp" // Emscripten window
#include "window/backends/glfw_window.hpp" // GLFW window

#include "renderer/renderer.hpp"
#include "renderer/backends/opengl_renderer.hpp"
#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <cmath>

const char* vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0"
;

const char* fragmentShaderSource = "#version 330 core\n"
    "uniform vec4 dynamicColor;\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = dynamicColor;\n"
    "}\0"
;

Window* window;

float pos = 0.5f;
float posSpeed = 0.1f;
float neg = -0.5f;
float negSpeed = 0.1f;
float green = 0.5f;
float greenSpeed = 0.1f;

float vertices[] = {
    neg, neg, 0.0f,
    pos, neg, 0.0f,
    0.0f, pos, 0.0f
};

unsigned int VBO;
unsigned int shaderProgram;

void render()
{   
    double deltaTime = window -> get_delta_time();

    pos += posSpeed * deltaTime;
    if (pos <= 0.3 || pos >= 0.8)
        posSpeed = -posSpeed;
    neg += negSpeed * deltaTime;
    if (neg <= -0.8 || neg >= -0.3)
        negSpeed = -negSpeed;
    green += greenSpeed * deltaTime;
    if (green <= 0.1 || green >= 0.9)
        greenSpeed = -greenSpeed;

    vertices[3] = pos;
    vertices[7] = pos;
    vertices[0] = neg;
    vertices[1] = neg;
    vertices[4] = neg;
    bindVertices(VBO, vertices, sizeof(vertices), BufferUsage::DYNAMIC_DRAW);

    updateShaderVariable(shaderProgram, "dynamicColor", 0.0f, green, 0.0f, 1.0f);

    clearWindow(0.0f, 0.0f, 0.0f, 1.0f);
    drawVertices();
}

void resize(int width, int height)
{
    setViewport(0, 0, width, height);
}

int main() {
    window = new GLFWWindow(800, 600, "Learn OpenGL");
    window -> set_resize_callback(resize);
    window -> set_render_callback(render);

    VBO = createBufferObject();
    bindVertices(VBO, vertices, sizeof(vertices), BufferUsage::DYNAMIC_DRAW);

    unsigned int VAO = createVertexArrayObject();
    VertexArrayAttributeManager* manager = createVertexArrayAttributeManager();

    addVertexArrayAttribute(manager, 0, 3, GL_FLOAT, false);
    bindVertexArrayAttributes(VAO, manager);

    unsigned int shaders[] = {
        compileShader(vertexShaderSource, ShaderType::VERTEX_SHADER),
        compileShader(fragmentShaderSource, ShaderType::FRAGMENT_SHADER)
    };

    shaderProgram = createShaderProgram(shaders, 2);

    deleteShader(shaders[0]);
    deleteShader(shaders[1]);

    useShaderProgram(shaderProgram);

    window -> set_main_loop();

    return 0;
}