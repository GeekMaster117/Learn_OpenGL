#include "window/window.hpp"

// #include "window/backends/emscripten_window.hpp" // Emscripten window
#include "window/backends/glfw_window.hpp" // GLFW window

#include "renderer/renderer.hpp"
#include "renderer/backends/opengl_renderer.hpp"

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

float vertices[] = {
    // positions         // colors
     0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
     0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
};

Window* window;

void render()
{   
    clearWindow(0.0f, 0.0f, 0.0f, 1.0f);
    OpenGLRenderer::drawVertices();
}

void resize(int width, int height)
{
    setViewport(0, 0, width, height);
}

void stopLoop()
{
    window -> stopLoop();
}

int main() {
    window = new GLFWWindow(800, 600, "Learn OpenGL");
    window -> set_resize_callback(resize);
    window -> set_render_callback(render);

    OpenGLRenderer* renderer = new OpenGLRenderer();

    unsigned int VBO = OpenGLRenderer::createBufferObject();
    OpenGLRenderer::bindVertices(VBO, vertices, sizeof(vertices), OpenGLRenderer::BufferUsage::DYNAMIC_DRAW);

    unsigned int VAO = renderer -> createVertexArrayObject();

    renderer -> addVertexArrayAttribute(VAO, 0, 3, GL_FLOAT, false);
    renderer -> addVertexArrayAttribute(VAO, 1, 3, GL_FLOAT, false);
    renderer -> bindVertexArrayAttributes(VAO);

    unsigned int shaders[] = {
        OpenGLRenderer::compileShader(vertexShaderSource, OpenGLRenderer::ShaderType::VERTEX_SHADER),
        OpenGLRenderer::compileShader(fragmentShaderSource, OpenGLRenderer::ShaderType::FRAGMENT_SHADER)
    };

    unsigned int shaderProgram = OpenGLRenderer::createShaderProgram(shaders, 2);

    OpenGLRenderer::deleteShader(shaders[0]);
    OpenGLRenderer::deleteShader(shaders[1]);

    OpenGLRenderer::useShaderProgram(shaderProgram);

    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, 'q', stopLoop);

    window -> set_main_loop();

    window -> closeWindow();
    GLFWWindow::terminate();

    return 0;
}