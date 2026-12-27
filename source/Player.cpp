#include "Player.hpp"
#include "scene/components/AnimationComponent.hpp"
#include <GLFW/glfw3.h>

void Player::Init() {

  AddComponent(new eng::CameraComponent());
  SetPosition(glm::vec3(0.0f, 0.0f, 2.0f));
  AddComponent(new eng::PlayerControllerComponent());

  auto gunObject = eng::GameObject::LoadGLTF("models/gun/scene.gltf");
  gunObject->SetParent(this);
  gunObject->SetPosition(glm::vec3(0.75f, -0.5f, -0.75f));
  gunObject->SetScale(glm::vec3(-1.0f, 1.0f, 1.0f));

  if (auto anim = gunObject->GetComponent<eng::AnimationComponent>()) {
    if (auto bullet = gunObject->FindChildByName("bullet_33")) {
      bullet->SetActive(false);
    }

    if (auto fire = gunObject->FindChildByName("BOOM_35")) {
      fire->SetActive(false);
    }
  }
  m_animationComponent = gunObject->GetComponent<eng::AnimationComponent>();
}

void Player::Update(float deltaTime) {

  eng::GameObject::Update(deltaTime);

  auto& input = eng::Engine::GetInstance().GetInputManager();
  if (input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
    if (m_animationComponent && !m_animationComponent->IsPlaying()) {
      if (m_animationComponent && !m_animationComponent->IsPlaying()) {
        m_animationComponent->Play("shoot", false);
      }
    }
  }
}
