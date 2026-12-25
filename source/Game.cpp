#include "Game.hpp"
#include "TestObject.hpp"
#include "graphics/Texture.hpp"
#include "io/FileSystem.hpp"
#include "physics/Collider.hpp"
#include "physics/RigidBody.hpp"
#include "render/Material.hpp"
#include "scene/GameObject.hpp"
#include "scene/components/AnimationComponent.hpp"
#include "scene/components/CameraComponent.hpp"
#include "scene/components/MeshComponent.hpp"
#include "scene/components/PhysicsComponent.hpp"
#include <GLFW/glfw3.h>

#include <memory>
#include <stb_image.h>

bool Game::Init() {

  auto fs = eng::FileSystem();
  auto texture = eng::Texture::Load("brick.png");

  m_scene = new eng::Scene();
  eng::Engine::GetInstance().SetScene(m_scene);
  auto camera = m_scene->CreateObject("Camera");
  camera->AddComponent(new eng::CameraComponent());
  camera->SetPosition(glm::vec3(0.0f, 0.0f, 2.0f));
  camera->AddComponent(new eng::PlayerControllerComponent());

  m_scene->SetMainCamera(camera);

  m_scene->CreateObject<TestObject>("TestObject");

  auto material = eng::Material::Load("materials/brick.mat");

  auto mesh = eng::Mesh::CreateBox();

  auto objectB = m_scene->CreateObject("objectA");
  objectB->AddComponent(new eng::MeshComponent(material, mesh));
  objectB->SetPosition(glm::vec3(0.0f, 2.0f, 2.0f));
  objectB->SetRotation(glm::vec3(0.0f, 2.0f, 0.0f));

  auto objectC = m_scene->CreateObject("objectA");
  objectC->AddComponent(new eng::MeshComponent(material, mesh));
  objectC->SetPosition(glm::vec3(2.0f, 2.0f, 2.0f));
  objectC->SetRotation(glm::vec3(0.0f, 2.0f, 2.0f));
  objectC->SetScale(glm::vec3(1.5f, 1.5f, 1.5f));

  // auto suzanneMesh = eng::Mesh::Load("models/Suzanne.gltf");
  // auto suzanneMaterial = eng::Material::Load("materials/suzanne.mat");

  // auto suzanneObj = m_scene->CreateObject("Suzanne");
  // suzanneObj->AddComponent(
  // new eng::MeshComponent(suzanneMaterial, suzanneMesh));

  auto suzanneObject = eng::GameObject::LoadGLTF("models/suzanne/Suzanne.gltf");
  suzanneObject->SetPosition(glm::vec3(0.0f, 0.0f, -5.0f));

  auto gunObject = eng::GameObject::LoadGLTF("models/gun/scene.gltf");
  gunObject->SetParent(camera);
  gunObject->SetPosition(glm::vec3(0.75f, -0.5f, -0.75f));
  gunObject->SetScale(glm::vec3(-1.0f, 1.0f, 1.0f));

  if (auto anim = gunObject->GetComponent<eng::AnimationComponent>()) {
    if (auto bullet = gunObject->FindChildByName("bullet_33")) {
      bullet->SetActive(false);
    }

    if (auto fire = gunObject->FindChildByName("BOOM_35")) {
      fire->SetActive(false);
    }

    anim->Play("shoot", true);
  }

  // Light object
  auto light = m_scene->CreateObject("Light");
  auto lightComp = new eng::LightComponent();
  lightComp->SetColor(glm::vec3(1.0f));
  light->AddComponent(lightComp);
  light->SetPosition(glm::vec3(0.0f, 5.0f, 0.0f));

  // Ground object
  auto ground = m_scene->CreateObject("Ground");
  ground->SetPosition(glm::vec3(0.0f, -5.0f, 0.0f));

  glm::vec3 groundExtents(20.0f, 2.0f, 20.0f);
  auto groundMesh = eng::Mesh::CreateBox(groundExtents);
  ground->AddComponent(new eng::MeshComponent(material, groundMesh));

  auto groundCollider = std::make_shared<eng::BoxCollider>(groundExtents);
  auto groundBody = std::make_shared<eng::RigidBody>(
      eng::BodyType::Static, groundCollider, 0.0f, 0.5f);
  ground->AddComponent(new eng::PhysicsComponent(groundBody));

  // Falling box object
  auto boxObj = m_scene->CreateObject("FallingBox");
  boxObj->AddComponent(new eng::MeshComponent(material, mesh));
  boxObj->SetPosition(glm::vec3(0.0f, 2.0f, 2.0f));
  boxObj->SetRotation(glm::quat(glm::vec3(1.0f, 2.0f, 0.0f)));
  auto boxCollider = std::make_shared<eng::BoxCollider>(glm::vec3(1.0f));
  auto boxBody = std::make_shared<eng::RigidBody>(eng::BodyType::Dynamic,
                                                  boxCollider, 5.0f, 0.5f);
  boxObj->AddComponent(new eng::PhysicsComponent(boxBody));

  camera->SetPosition(glm::vec3(0.0f, 1.0f, 7.0f));
  return true;
}

void Game::Update(float deltaTime) { m_scene->Update(deltaTime); }

void Game::Destroy() {}
