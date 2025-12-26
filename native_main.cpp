#include "window/window.hpp"
#include "window/backends/glfw_window.hpp"

#include "renderer/renderer.hpp"

#include "key/key.hpp"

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

float vertices[] = {
    // positions         // colors
     0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
     0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
};

Window* window;

void render()
{   
    Renderer::clearWindow(0.0f, 0.0f, 0.0f, 1.0f);
    Renderer::drawVertices();
}

void resize(int width, int height)
{
    Renderer::setViewport(0, 0, width, height);
}

void stopLoop()
{
    window -> stopLoop();
}

int main() {
    window = new GLFWWindow(800, 600, "Learn OpenGL");
    window -> set_resize_callback(resize);
    window -> set_render_callback(render);

    Renderer* renderer = new Renderer();

    unsigned int VBO = Renderer::createBufferObject();
    Renderer::bindVertices(VBO, vertices, sizeof(vertices), Renderer::BufferUsage::DYNAMIC_DRAW);

    unsigned int VAO = renderer -> createVertexArrayObject();

    renderer -> addVertexArrayAttribute(VAO, 0, 3, Renderer::AttributeType::FLOAT, false);
    renderer -> addVertexArrayAttribute(VAO, 1, 3, Renderer::AttributeType::FLOAT, false);
    renderer -> bindVertexArrayAttributes(VAO);

    unsigned int shaders[] = {
        Renderer::compileShader(vertexShaderSource, Renderer::ShaderType::VERTEX_SHADER),
        Renderer::compileShader(fragmentShaderSource, Renderer::ShaderType::FRAGMENT_SHADER)
    };

    unsigned int shaderProgram = Renderer::createShaderProgram(shaders, 2);

    Renderer::deleteShader(shaders[0]);
    Renderer::deleteShader(shaders[1]);

    Renderer::useShaderProgram(shaderProgram);

    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_ESCAPE, stopLoop);

    window -> set_main_loop();

    window -> closeWindow();
    GLFWWindow::terminate();

    return 0;
}