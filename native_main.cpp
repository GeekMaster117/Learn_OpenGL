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

const float vertices[] = {
    // positions        // colors
    0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f,  0.5f, 0.0,  1.0f, 1.0f, 0.0f
};
const unsigned int indices[] = {
    0, 1, 3,
    1, 2, 3
};

Window* window;
float backgroundColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};

void render()
{
    Renderer::clearWindow(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]);
    Renderer::drawElements(0, 6, Renderer::AttributeType::UNSIGNED_INT);
}

void resize(int width, int height)
{
    Renderer::setViewport(0, 0, width, height);
}

void setBackgroundWhite()
{
    backgroundColor[0] = 1.0f;
    backgroundColor[1] = 1.0f;
    backgroundColor[2] = 1.0f;
}

void setBackgroundBlack()
{
    backgroundColor[0] = 0.0f;
    backgroundColor[1] = 0.0f;
    backgroundColor[2] = 0.0f;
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

    const unsigned int VBO = Renderer::createBufferObject();
    Renderer::bindVertices(VBO, vertices, sizeof(vertices), Renderer::BufferUsage::STATIC_DRAW);

    const unsigned int VAO = renderer -> createVertexArrayObject();
    renderer -> addVertexArrayAttribute(VAO, 0, 3, Renderer::AttributeType::FLOAT, false);
    renderer -> addVertexArrayAttribute(VAO, 1, 3, Renderer::AttributeType::FLOAT, false);
    renderer -> bindVertexArrayAttributes(VAO);

    const unsigned int EBO = Renderer::createBufferObject();
    Renderer::bindElementIndices(EBO, indices, sizeof(indices), Renderer::BufferUsage::STATIC_DRAW);

    const unsigned int shaders[] = {
        Renderer::compileShader(vertexShaderSource, Renderer::ShaderType::VERTEX_SHADER),
        Renderer::compileShader(fragmentShaderSource, Renderer::ShaderType::FRAGMENT_SHADER)
    };

    const unsigned int shaderProgram = Renderer::createShaderProgram(shaders, 2);

    Renderer::deleteShader(shaders[0]);
    Renderer::deleteShader(shaders[1]);

    Renderer::useShaderProgram(shaderProgram);

    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_ESCAPE, stopLoop);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_W, setBackgroundWhite);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_B, setBackgroundBlack);

    window -> set_main_loop();

    window -> closeWindow();
    GLFWWindow::terminate();

    return 0;
}