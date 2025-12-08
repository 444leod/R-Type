/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** AttackSystem.hpp
*/

#ifndef ATTACK_SYSTEM_HPP
#define ATTACK_SYSTEM_HPP

#include <PremadeSystems/Update/AUpdateSystem.hpp>
#include <cmath>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Hitbox.hpp"
#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/Velocity.hpp"
#include "PremadeComponents/WorldTransform.hpp"

#include "Components/Arrow.hpp"
#include "Components/Target.hpp"
#include "Components/Weapon.hpp"

const Sprite ARROW_SPRITE(
    "assets/orchera/Factions/Knights/Troops/Archer/Arrow/Arrow.png",
    {1, 1},
    {64 / 2, 64 / 2},
    IntRect{.left = 0, .top = 0, .width = 64, .height = 64}
);

const std::map<std::pair<float, float>, std::pair<std::int8_t, std::int8_t>> DIRECTIONS_MAP = {
    {{-22.5, 22.5}, {1, 0}},
    {{22.5, 67.5}, {1, 1}},
    {{67.5, 112.5}, {0, 1}},
    {{112.5, 157.5}, {-1, 1}},
    {{-67.5, -22.5}, {1, -1}},
    {{-112.5, -67.5}, {0, -1}},
    {{-157.5, -112.5}, {-1, -1}},
    {{-180.0, -157.5}, {-1, 0}},
    {{157.5, 180.0}, {-1, 0}}
};

const std::map<std::pair<std::int8_t, std::int8_t>, std::pair<std::pair<int, int>, int>> DIRECTIONS = {
    {{0, -1}, {{0, 0}, 1}},
    {{1, -1}, {{0, 192}, 1}},
    {{1, 0}, {{0, 192 * 2}, 1}},
    {{1, 1}, {{0, 192 * 3}, 1}},
    {{0, 1}, {{0, 192 * 4}, 1}},
    {{0, 0}, {{0, 192 * 4}, 1}},
    {{-1, 1}, {{0, 192 * 3}, -1}},
    {{-1, 0}, {{0, 192 * 2}, -1}},
    {{-1, -1}, {{0, 192}, -1}}
};

class AttackSystem final : public engine::AUpdateSystem {
  public:
    AttackSystem() : AUpdateSystem("AttackSystem") {}

    void execute(ecs::Registry& registry, const double& deltaTime) final
    {
        registry.view<Transform, Weapon, Target>().each(
            [&](const ecs::Entity& entity, const Transform& transform, Weapon& weapon, const Target& target) {
                if (target.state != Target::State::ATTACKING)
                    return;
                std::visit(
                    [&](auto& weaponType) {
                        weaponType.shootCooldown -= deltaTime;

                        if (weaponType.shootCooldown <= 0) {
                            if (!registry.has_any_of<Transform>(target.target))
                                return;

                            const auto targetCoords = registry.get<Transform>(target.target);

                            const double dx = targetCoords.x - transform.x;
                            const double dy = targetCoords.y - transform.y;
                            const double angle = std::atan2(dy, dx) * 180 / M_PI;

                            std::pair<std::int8_t, std::int8_t> direction = {0, 0};

                            for (const auto& [range, dir] : DIRECTIONS_MAP) {
                                if (angle >= range.first && angle < range.second) {
                                    direction = dir;
                                    break;
                                }
                            }

                            const auto& [frame, directionX] = DIRECTIONS.at(direction);

                            Attack(
                                registry,
                                weaponType,
                                entity,
                                transform,
                                {targetCoords.x, targetCoords.y},
                                directionX,
                                frame,
                                angle
                            );
                            weaponType.shootCooldown = weaponType.shootDelay;
                        }
                    },
                    weapon.weapon
                );
            }
        );
    }

  private:
    static void Attack(
        ecs::Registry& registry,
        Bow& bow,
        const ecs::Entity& player,
        const Transform& source,
        const std::pair<float, float>&,
        const int directionX,
        const std::pair<int, int>& frame,
        const double angle
    )
    {
        auto& sprite = registry.get<Sprite>(player);

        sprite.textureRect = IntRect(frame.first, 192 * 2 + frame.second, 192, 192);
        sprite.scale = {directionX, 1};

        if (!registry.has_any_of<Animation>(player))
            registry.addComponent(player, Animation{});

        auto& [elapsedTime, frameSize, frameDuration, frameCount, loop, currentFrame, onEnd] =
            registry.get<Animation>(player);
        frameCount = 8;
        frameDuration = bow.attackSpeed / 8;
        loop = false;
        currentFrame = 0;
        elapsedTime = 0;
        onEnd = [&, angle, source](ecs::Entity) { // to change NOW
            const auto arrow = registry.create();

            registry.addComponent(
                arrow, Transform{.x = source.x, .y = source.y, .z = 1, .rotation = static_cast<float>(angle)}
            );
            registry.addComponent(
                arrow, WorldTransform{.x = source.x, .y = source.y, .z = 1, .rotation = static_cast<float>(angle)}
            );

            registry.addComponent(arrow, ARROW_SPRITE);
            registry.addComponent(
                arrow,
                Velocity{
                    .x = static_cast<float>(std::cos(angle * M_PI / 180.0f)) * 500,
                    .y = static_cast<float>(std::sin(angle * M_PI / 180.0f)) * 500
                }
            );

            registry.addComponent(
                arrow,
                Hitbox{
                    .shape = shape::Circle{.radius = 10, .fillColor = {255, 100, 100, 255}},
                }
            );

            // registry.addComponent(arrow, Debug{});

            registry.addComponent(
                arrow,
                Arrow{
                    .range = bow.range,
                    .pierce = bow.pierce,
                    .damage = bow.damage,
                }
            );
        };
    }
};

#endif // ATTACK_SYSTEM_HPP
