#include <App.h>
#include <common/Constants.h>
#include <float.h>
#include <lib/windows.h>
#include <render/lib/opengl.h>

Game* App::_game = nullptr;
bool App::_isFullScreenActive = false;

void App::moveConsoleToCorner() {
    HWND cmdWnd = GetConsoleWindow();
    if (cmdWnd != nullptr) {
        int xPos = 0;
        int yPos = 0;
        int width = 800;
        int height = 800;
        MoveWindow(cmdWnd, xPos, yPos, width, height, true);
    }
}

void App::setFullScreenMode(GLFWwindow* window) {
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
}

void App::onResize(GLFWwindow*, int width, int) noexcept {
    int scaledHeight = (int)((float)width / Constants::screenAspect);
    glViewport(0, 0, width, scaledHeight);
    ResizeScreenEventArgs args(width, scaledHeight);
    _game->raiseEvent(Events::onResizeScreen, args);
}

void App::onKeyInput(GLFWwindow* window, int key, int, int action, int) noexcept {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    } else if (key == GLFW_KEY_BACKSPACE && action == GLFW_PRESS) {
        if (_isFullScreenActive) {
            setWindowedMode(window);
        } else {
            setFullScreenMode(window);
        }
        _isFullScreenActive = !_isFullScreenActive;
    }
}

void App::setWindowedMode(GLFWwindow* window) {
    const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
    glfwSetWindowMonitor(window, NULL,
        (mode->width - Constants::screenWidth) / 2 + 350, (mode->height - Constants::screenHeight) / 2,
        Constants::screenWidth, Constants::screenHeight,
        GLFW_DONT_CARE);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

GLFWwindow* App::initMainWindow() {
    if (glfwInit() == GLFW_FALSE) throw AppException();
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
    GLFWwindow* window = glfwCreateWindow(Constants::screenWidth, Constants::screenHeight, Constants::title, nullptr, nullptr);
    if (window == nullptr) { glfwTerminate(); throw AppException(); }
    setWindowedMode(window);
    glfwSetKeyCallback(window, onKeyInput);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, onResize);
    if (glewInit() != GLEW_OK) throw AppException();
    glEnable(GL_MULTISAMPLE);
    glfwSwapInterval(0); // VSync disabled
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(glDebugOutput, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    moveConsoleToCorner();

    return window;
}

void App::run() {
    GLFWwindow* window = initMainWindow();
    _game = &GameFactory::make();
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    ResizeScreenEventArgs args(viewport[2], viewport[3]);
    _game->raiseEvent(Events::onResizeScreen, args);
    double lastTime = glfwGetTime();
    double modelAccumulator = 0.0, renderAccumulator = 0.0;
    while (!glfwWindowShouldClose(window)) {
        double currentTime = glfwGetTime();
        modelAccumulator += currentTime - lastTime;
        renderAccumulator += currentTime - lastTime;
        lastTime = currentTime;
        if (modelAccumulator >= Constants::modelDeltaTimeSec) {
            _game->update();
            modelAccumulator -= Constants::modelDeltaTimeSec;
        }
        if (renderAccumulator >= Constants::renderDeltaTimeSec) {
            _game->render();
            renderAccumulator -= Constants::renderDeltaTimeSec;
            glfwSwapBuffers(window);
        }
        glfwPollEvents();
    }
    glfwTerminate();
}

int main(int, char**) {
    unsigned int state;
    _controlfp_s(&state, 0, _EM_ZERODIVIDE | _EM_INVALID); // аппаратные исключения

    // если игра запущена в полноэкранном режиме и возникает исключение, то мы не можем увидеть ошибку в студии
    // можно перенести главное окно студии на другой виртуальный десктоп и там подолжить работать с ней

    App::run();

    return 0;
}
