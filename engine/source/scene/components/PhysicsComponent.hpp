#pragma once
#include "physics/RigidBody.hpp"
#include "scene/Component.hpp"

namespace eng {

class PhysicsComponent : public Component {

  COMPONENT(PhysicsComponent)
public:
  PhysicsComponent() = default;
  PhysicsComponent(const std::shared_ptr<RigidBody>& body);

  void Init() override;
  void Update(float deltaTime) override;

private:
  std::shared_ptr<RigidBody> m_rigidBody;
};

} // namespace eng
