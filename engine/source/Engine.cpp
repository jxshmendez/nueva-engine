// clang-format off
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// clang-format on
#include "Engine.hpp"
#include "input/InputManager.hpp"
#include "physics/PhysicsManager.hpp"
#include "render/RenderQueue.hpp"
#include "scene/components/CameraComponent.hpp"
#include <iostream>
#include <vector>

namespace eng {

void keyCallback(GLFWwindow* window, int key, int, int action, int) {

  auto& inputManager = eng::Engine::GetInstance().GetInputManager();
  if (action == GLFW_PRESS) {
    inputManager.SetKeyPressed(key, true);
  } else if (action == GLFW_RELEASE) {
    inputManager.SetKeyPressed(key, false);
  }
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int) {

  auto& inputManager = eng::Engine::GetInstance().GetInputManager();
  if (action == GLFW_PRESS) {
    inputManager.SetMouseButtonPressed(button, true);
  } else if (action == GLFW_RELEASE) {
    inputManager.SetMouseButtonPressed(button, false);
  }
}

void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {

  auto& inputManager = eng::Engine::GetInstance().GetInputManager();

  inputManager.SetMousePositionOld(inputManager.GetMousePositionCurrent());

  glm::vec2 currentPos(static_cast<float>(xpos), static_cast<float>(ypos));
  inputManager.SetMousePositionCurrent(currentPos);

  inputManager.SetMousePositionChanged(true);
}

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
  glViewport(0, 0, width, height);
}

Engine& Engine::GetInstance() {

  static Engine instance;
  return instance;
}

bool Engine::Init(int width, int height) {

  if (!m_application) {
    return false;
  }

  if (!glfwInit()) {
    return false;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  m_window = glfwCreateWindow(width, height, "GAME", nullptr, nullptr);

  if (m_window == nullptr) {

    std::cout << "Error creating window" << std::endl;
    glfwTerminate();
    return false;
  }

  glfwMakeContextCurrent(m_window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {

    glfwTerminate();
    return false;
  }

  glfwSetKeyCallback(m_window, keyCallback);
  glfwSetMouseButtonCallback(m_window, mouseButtonCallback);
  glfwSetCursorPosCallback(m_window, cursorPositionCallback);
  glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);
  glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  int fbWidth = 0, fbHeight = 0;
  glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);
  glViewport(0, 0, fbWidth, fbHeight);

  m_graphicsAPI.Init();
  m_physicsManager.Init();
  return m_application->Init();
}

void Engine::Run() {

  if (!m_application) {
    return;
  }

  m_lastTimePoint = std::chrono::steady_clock::now();
  while (!glfwWindowShouldClose(m_window) &&
         !m_application->NeedsToBeClosed()) {

    glfwPollEvents();

    auto now = std::chrono::steady_clock::now();
    float deltaTime =
        std::chrono::duration<float>(now - m_lastTimePoint).count();
    m_lastTimePoint = now;

    m_physicsManager.Update(deltaTime);

    m_application->Update(deltaTime);

    m_graphicsAPI.SetClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    m_graphicsAPI.ClearBuffers();

    CameraData cameraData;
    std::vector<LightData> lights;

    int width, height = 0;
    glfwGetWindowSize(m_window, &width, &height);
    float aspect = height > 0
                       ? static_cast<float>(width) / static_cast<float>(height)
                       : 1.0f;

    if (m_currentScene) {

      if (auto cameraObject = m_currentScene->GetMainCamera()) {

        auto cameraComponent = cameraObject->GetComponent<CameraComponent>();
        if (cameraComponent) {

          cameraData.viewMatrix = cameraComponent->GetViewMatrix();
          cameraData.projectionMatrix =
              cameraComponent->GetProjectionMatrix(aspect);
          cameraData.position = cameraObject->GetWorldPosition();
        }
      }

      lights = m_currentScene->CollectLights();
    }

    m_renderQueue.Draw(m_graphicsAPI, cameraData, lights);

    glfwSwapBuffers(m_window);

    m_inputManager.SetMousePositionOld(
        m_inputManager.GetMousePositionCurrent());

    m_inputManager.SetMousePositionChanged(false);
  }
}

void Engine::Destroy() {

  if (m_application) {
    m_application->Destroy();
    m_application.reset();
    glfwTerminate();
    m_window = nullptr;
  }
}

void Engine::SetApplication(Application* app) { m_application.reset(app); }

Application* Engine::GetApplication() { return m_application.get(); }

InputManager& Engine::GetInputManager() { return m_inputManager; }

GraphicsAPI& Engine::GetGraphicsAPI() { return m_graphicsAPI; }

RenderQueue& Engine::GetRenderQueue() { return m_renderQueue; }

PhysicsManager& Engine::GetPhysicsManager() { return m_physicsManager; }

FileSystem& Engine::GetFileSystem() { return m_fileSystem; }

TextureManager& Engine::GetTextureManager() { return m_textureManager; }

void Engine::SetScene(Scene* scene) { m_currentScene.reset(scene); }

Scene* Engine::GetScene() { return m_currentScene.get(); }

} // namespace eng
