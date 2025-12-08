/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** MonsterUpdateSystem.hpp
*/

#ifndef PLAYER_MONSTER_COLLISION_SYSTEM_HPP
#define PLAYER_MONSTER_COLLISION_SYSTEM_HPP

#include <PremadeSystems/Update/AUpdateSystem.hpp>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Hitbox.hpp"
#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/Velocity.hpp"

#include "Components/DamageProtection.hpp"
#include "Components/Health.hpp"
#include "Components/Monster.hpp"
#include "Utils/CollisionDetection.hpp"

class PlayerMonsterCollisionSystem final : public engine::AUpdateSystem {
  public:
    explicit PlayerMonsterCollisionSystem(ecs::Entity player)
        : AUpdateSystem("PlayerMonsterCollisionSystem"), _player(player)
    {}

    void execute(ecs::Registry& registry, const double&) final
    {
        if (registry.has_any_of<DamageProtection>(_player))
            return;
        const auto pTransform = registry.get<Transform>(_player);
        const auto pHitbox = registry.get<Hitbox>(_player);

        registry.view<Monster, Hitbox, Transform>().each(
            [&](const ecs::Entity&, const Monster&, const Hitbox& monsterHitbox, const Transform& monsterTransform) {
                if (collision::CheckCollision(pHitbox, pTransform, monsterHitbox, monsterTransform)) {
                    // Handle collision (e.g., reduce player health)
                    registry.get<Health>(_player).health -= 10;
                    registry.addComponent<DamageProtection>(_player, DamageProtection{.duration = 0.3f});
                }
            }
        );
    }

  private:
    ecs::Entity _player;
};

#endif // PLAYER_MONSTER_COLLISION_SYSTEM_HPP
