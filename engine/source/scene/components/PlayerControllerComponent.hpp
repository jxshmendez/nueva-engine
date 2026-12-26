#pragma once

#include "scene/Component.hpp"

namespace eng {

class PlayerControllerComponent : public Component {
  COMPONENT(PlayerControllerComponent)
public:
  void Update(float deltaTime) override;

private:
  float m_sensitivity = 10.0f;
  float m_moveSpeed = 1.0f;
  float m_xRot = 0.0f;
  float m_yRot = 0.0f;
};

} // namespace eng
