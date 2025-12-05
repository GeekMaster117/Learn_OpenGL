#include "window/window.hpp"

// #include "window/backends/emscripten_window.hpp" // Emscripten window
#include "window/backends/glfw_window.hpp" // GLFW window

#include "renderer/renderer.hpp"
#include "renderer/backends/opengl_renderer.hpp"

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

Window* window;

float y = -0.5f;
float speed = 0.1f;

float vertices[] = {
    -0.5f, y, 0.0f,
    0.5f, -0.5f, 0.0f,
    0.0f,  0.5f, 0.0f
};

unsigned int VBO;

void render()
{
    y += speed * window -> get_delta_time();
    if (y >= -0.3 || y <= -0.8)
        speed = -speed;

    vertices[1] = y;
    bindVertices(VBO, vertices, sizeof(vertices), BufferUsage::DYNAMIC_DRAW);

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

    unsigned int VAO = createAttributeObject();
    bindVertexAttributes(VAO, 0, 3, GL_FLOAT, 3 * sizeof(float));

    unsigned int shaders[] = {
        compileShader(vertexShaderSource, ShaderType::VERTEX_SHADER),
        compileShader(fragmentShaderSource, ShaderType::FRAGMENT_SHADER)
    };

    unsigned int shaderProgram = createShaderProgram(shaders, 2);

    deleteShader(shaders[0]);
    deleteShader(shaders[1]);

    useShaderProgram(shaderProgram);

    window -> set_main_loop();

    return 0;
}