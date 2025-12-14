#include "window/window.hpp"

// #include "window/backends/emscripten_window.hpp" // Emscripten window
#include "window/backends/glfw_window.hpp" // GLFW window

#include "renderer/renderer.hpp"
#include "renderer/backends/opengl_renderer.hpp"
#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <cmath>

const char* vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aColor;\n"
    "out vec3 ourColor;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos, 1.0);\n"
    "   ourColor = aColor;\n"
    "}\0"
;

const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec3 ourColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(ourColor, 1.0);\n"
    "}\0"
;

Window* window;

float vertices[] = {
    // positions         // colors
     0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
     0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
}; 

unsigned int VBO;
unsigned int shaderProgram;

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
    window = new GLFWWindow(800, 600, "Learn OpenGL");
    window -> set_resize_callback(resize);
    window -> set_render_callback(render);

    VBO = createBufferObject();
    bindVertices(VBO, vertices, sizeof(vertices), BufferUsage::DYNAMIC_DRAW);

    unsigned int VAO = createVertexArrayObject();
    VertexArrayAttributeManager* manager = createVertexArrayAttributeManager();

    addVertexArrayAttribute(manager, 0, 3, GL_FLOAT, false);
    addVertexArrayAttribute(manager, 1, 3, GL_FLOAT, false);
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