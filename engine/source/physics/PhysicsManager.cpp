#include "physics/PhysicsManager.hpp"
#include "BulletCollision/CollisionDispatch/btCollisionDispatcher.h"
#include "BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h"
#include "LinearMath/btScalar.h"
#include "LinearMath/btVector3.h"

#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

namespace eng {

PhysicsManager::PhysicsManager() {}

PhysicsManager::~PhysicsManager() {}

void PhysicsManager::Init() {

  m_broadphase =
      std::make_unique<btDbvtBroadphase>(); // broad phase collision detection
  m_collisionConfig = std::make_unique<btDefaultCollisionConfiguration>();
  m_dispatcher =
      std::make_unique<btCollisionDispatcher>(m_collisionConfig.get());
  m_solver = std::make_unique<btSequentialImpulseConstraintSolver>();
  m_world = std::make_unique<btDiscreteDynamicsWorld>(
      m_dispatcher.get(), m_broadphase.get(), m_solver.get(),
      m_collisionConfig.get());

  m_world->setGravity(btVector3(0, -9.81f, 0));
}

void PhysicsManager::Update(float deltaTime) {

  const btScalar fixedTimeStep = 1.0f / 60.0f;
  const int maxSubsteps = 4;
  m_world->stepSimulation(deltaTime, maxSubsteps, fixedTimeStep);
}

btDiscreteDynamicsWorld* PhysicsManager::GetWorld() { return m_world.get(); }

} // namespace eng
