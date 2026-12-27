#pragma once

#include "physics/KinematicCharacterController.hpp"
#include "scene/Component.hpp"
#include <memory>

namespace eng {

class PlayerControllerComponent : public Component {
  COMPONENT(PlayerControllerComponent)
public:
  void Init() override;
  void Update(float deltaTime) override;

private:
  float m_sensitivity = 10.0f;
  float m_moveSpeed = 10.0f;
  float m_xRot = 0.0f;
  float m_yRot = 0.0f;
  std::unique_ptr<KinematicCharacterController> m_kinematicController;
};

} // namespace eng
