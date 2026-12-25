#pragma once
// clang-format off
#include "Application.hpp"
#include "graphics/GraphicsAPI.hpp"
#include "graphics/Texture.hpp"
#include "input/InputManager.hpp"
#include "io/FileSystem.hpp"
#include "render/RenderQueue.hpp"
#include "scene/Scene.hpp"
#include "physics/PhysicsManager.hpp"
#include <chrono>
#include <memory>

//clang-format on
struct GLFWwindow;
namespace eng {

class Application;
class Engine {
public:
  static Engine& GetInstance();

private:
  Engine() = default;
  Engine(const Engine&) = delete;
  Engine(Engine&&) = delete;
  Engine& operator=(const Engine&) = delete;
  Engine& operator=(Engine&&) = delete;

public:
  bool Init(int width, int height);
  void Run();
  void Destroy();

  void SetApplication(Application* app);
  Application* GetApplication();
  InputManager& GetInputManager();
  GraphicsAPI& GetGraphicsAPI();
  RenderQueue& GetRenderQueue();
  PhysicsManager& GetPhysicsManager();
  FileSystem& GetFileSystem();
  TextureManager& GetTextureManager();

  void SetScene(Scene* scene);
  Scene* GetScene();

private:
  std::unique_ptr<Application> m_application;
  std::chrono::steady_clock::time_point m_lastTimePoint;
  GLFWwindow* m_window = nullptr;
  InputManager m_inputManager;
  GraphicsAPI m_graphicsAPI;
  RenderQueue m_renderQueue;
  FileSystem m_fileSystem;
  TextureManager m_textureManager;
  PhysicsManager m_physicsManager;
  std::unique_ptr<Scene> m_currentScene;
};
} // namespace eng
