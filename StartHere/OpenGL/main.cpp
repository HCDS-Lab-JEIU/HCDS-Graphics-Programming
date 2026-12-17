#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

GLuint compileShader(GLenum stage, const char* filename)
{
    // CMake에서 지정한 원본 폴더를 사용하므로 실행 위치와 무관하다.
    auto path = std::filesystem::u8path(SHADER_DIR) / filename;
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Cannot open " + path.u8string());
    std::ostringstream buffer;
    buffer << input.rdbuf();
    std::string text = buffer.str();
    const char* source = text.c_str();

    GLuint shader = glCreateShader(stage);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        std::string log(length, '\0');
        glGetShaderInfoLog(shader, length, nullptr, log.data());
        throw std::runtime_error(std::string(filename) + " compile error\n" + log);
    }
    return shader;
}

GLuint createProgram()
{
    GLuint vertex = compileShader(GL_VERTEX_SHADER, "triangle.vert");
    GLuint fragment = compileShader(GL_FRAGMENT_SHADER, "triangle.frag");
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::string log(length, '\0');
        glGetProgramInfoLog(program, length, nullptr, log.data());
        throw std::runtime_error("Program link error\n" + log);
    }
    return program;
}

int main()
{
    // 1. 창과 컨텍스트를 만든 다음, 드라이버에서 함수 주소를 얻는다.
    glfwSetErrorCallback([](int code, const char* reason) {
        std::cerr << "GLFW " << code << " " << reason << '\n';
    });
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(960, 540, "HCDS Lab | OpenGL", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "GLAD could not load OpenGL functions\n";
        glfwTerminate();
        return 1;
    }
    std::cout << "Renderer  " << glGetString(GL_RENDERER) << '\n'
              << "OpenGL    " << glGetString(GL_VERSION) << '\n'
              << "GLSL      " << glGetString(GL_SHADING_LANGUAGE_VERSION) << '\n';
    glfwSwapInterval(1);

    // 2. GLSL 두 파일을 컴파일하고 서로 맞물리는지 링크한다.
    GLuint program;
    try {
        program = createProgram();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        glfwTerminate();
        return 1;
    }

    // 3. VBO에 정점 세 개를 담고 VAO에 각 속성의 위치와 간격을 기록한다.
    const float vertices[] = {
        // x      y       r      g      b
         0.0f,  0.7f,   1.00f, 0.46f, 0.42f,
        -0.7f, -0.6f,   0.21f, 0.91f, 0.81f,
         0.7f, -0.6f,   0.23f, 0.50f, 1.00f
    };
    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    constexpr GLsizei stride = 5 * sizeof(float);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                          reinterpret_cast<void*>(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // 4. 준비한 자원을 매 프레임 재사용한다.
    while (!glfwWindowShouldClose(window)) {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.035f, 0.055f, 0.105f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
