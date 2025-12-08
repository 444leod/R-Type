/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** MonsterUpdateSystem.hpp
*/

#ifndef ARROW_MONSTER_COLLISION_SYSTEM_HPP
#define ARROW_MONSTER_COLLISION_SYSTEM_HPP

#include <PremadeSystems/Update/AUpdateSystem.hpp>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Hitbox.hpp"
#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/Velocity.hpp"

#include "../../../Components/Arrow.hpp"
#include "../../../Components/DamageProtection.hpp"
#include "../../../Components/Health.hpp"
#include "../../../Components/Monster.hpp"
#include "Utils/CollisionDetection.hpp"

class ArrowMonsterCollisionSystem final : public engine::AUpdateSystem {
  public:
    explicit ArrowMonsterCollisionSystem() : AUpdateSystem("ArrowMonsterCollisionSystem") {}

    void execute(ecs::Registry& registry, const double&) final
    {
        auto arrows = registry.view<Arrow, Transform, Hitbox>();
        auto monsters = registry.view<Monster, Transform, Hitbox, Health>();

        std::vector<ecs::Entity> arrowsToRemove;

        arrows.each([&](const ecs::Entity& arrowEntity,
                        Arrow& arrow,
                        const Transform& arrowTransform,
                        const Hitbox& arrowHitbox) {
            for (auto&& [monsterEntity, _, monsterTransform, monsterHitbox, health] : monsters) {
                if (collision::CheckCollision(arrowHitbox, arrowTransform, monsterHitbox, monsterTransform)) {
                    health.health -= arrow.damage;

                    registry.addComponent(monsterEntity, DamageProtection{.duration = 0.3f});

                    health.health -= arrow.damage;
                    if (arrow.pierce > 0) {
                        arrow.pierce--;
                    } else {
                        registry.remove(arrowEntity);
                        return;
                    }
                }
            }
        });
    }
};

#endif // ARROW_MONSTER_COLLISION_SYSTEM_HPP
