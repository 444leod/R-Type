/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ParalaxSystem
*/

#ifndef TRANSFORM_SYSTEM_HPP_
#define TRANSFORM_SYSTEM_HPP_

#include <PremadeSystems/Update/AUpdateSystem.hpp>

#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/WorldTransform.hpp"

class TransformSystem final : public engine::AUpdateSystem {
  public:
    TransformSystem() : AUpdateSystem("TransformSystem") {}

    void execute(ecs::Registry& registry, const double& deltaTime) override
    {
        registry.view<WorldTransform, Transform>().each(
            [deltaTime](WorldTransform& worldTransform, Transform& transform) {
                worldTransform.x = transform.x;
                worldTransform.y = transform.y;
                worldTransform.z = transform.z;
                worldTransform.rotation = transform.rotation;
            }
        );
    }
};

#endif /* !TRANSFORM_SYSTEM_HPP_ */
