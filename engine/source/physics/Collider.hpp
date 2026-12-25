#pragma once

#include "BulletCollision/CollisionShapes/btCollisionShape.h"
#include "glm/ext/vector_float3.hpp"
namespace eng {

class Collider {
public:
  virtual ~Collider();
  btCollisionShape* GetShape();

protected:
  btCollisionShape* m_shape = nullptr;
};

class BoxCollider : public Collider {
public:
  BoxCollider(const glm::vec3& extents);
};

class SphereCollider : public Collider {
public:
  SphereCollider(float radius);
};

class CapsuleCollider : public Collider {
public:
  CapsuleCollider(float radius, float height);
};
} // namespace eng
