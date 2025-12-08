/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** MonsterUpdateSystem.hpp
*/

#ifndef MONSTER_UPDATE_SYSTEM_HPP
#define MONSTER_UPDATE_SYSTEM_HPP

#include <PremadeSystems/Update/AUpdateSystem.hpp>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Hitbox.hpp"
#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/Velocity.hpp"
#include "PremadeComponents/WorldTransform.hpp"

#include "../../../Components/Health.hpp"
#include "../../../Components/Monster.hpp"
#include "Config.hpp"

const auto GOBLIN_SPRITE = Sprite(
    "assets/orchera/Factions/Goblins/Troops/TNT/Red/TNT_Red.png",
    {1, 1},
    {192 / 2, 192 / 2},
    IntRect{.left = 0, .top = 0, .width = 192, .height = 192}
);

const auto GOBLIN_ANIMATION = Animation{
    .elapsedTime = 0,
    .frameSize = {192, 192},
    .frameDuration = 0.20f,
    .frameCount = 6,
    .loop = true,
    .currentFrame = 0,
};

const auto TORCH_SPRITE = Sprite(
    "assets/orchera/Factions/Goblins/Troops/Torch/Red/Torch_Red.png",
    {1, 1},
    {192 / 2, 192 / 2},
    IntRect{.left = 0, .top = 0, .width = 192, .height = 192}
);

const auto TORCH_ANIMATION = Animation{
    .elapsedTime = 0,
    .frameSize = {192, 192},
    .frameDuration = 0.20f,
    .frameCount = 7,
    .loop = true,
    .currentFrame = 0,
};

const double SPAWN_DELAY = 0.25f;

class MonsterUpdateSystem final : public engine::AUpdateSystem {
  public:
    explicit MonsterUpdateSystem() : AUpdateSystem("MonsterUpdateSystem") {}

    void execute(ecs::Registry& registry, const double& deltaTime) override
    {
        spawnMonster(registry, deltaTime);
        UpdateVelocity(registry);
    }

  private:
    double _spawnCooldown = 0.f;

    void spawnMonster(ecs::Registry& registry, const double& deltaTime)
    {
        _spawnCooldown -= deltaTime;
        if (_spawnCooldown > 0)
            return;

        _spawnCooldown = SPAWN_DELAY;

        const auto entity = registry.create();
        const auto randX = std::rand() % (598 - 140) + 70;
        const auto randY = std::rand() % (1012 - (70 + 200)) + 200;
        // std::cout << "Spawning monster at " << randX << ", " << randY << std::endl;
        registry.addComponent(entity, Monster{});
        registry.addComponent(
            entity, Transform{.x = static_cast<float>(randX), .y = static_cast<float>(randY), .z = 0, .rotation = 0}
        );
        registry.addComponent(
            entity,
            WorldTransform{.x = static_cast<float>(randX), .y = static_cast<float>(randY), .z = 0, .rotation = 0}
        );
        registry.addComponent(entity, Hitbox{.shape = shape::Circle{.radius = 30, .fillColor = {0, 255, 255, 80}}});
        // registry.addComponent(entity, Debug{});
        registry.addComponent(entity, Health{.health = 100, .maxHealth = 100});

        if (std::rand() % 2 == 0) {
            registry.addComponent(entity, TORCH_SPRITE);
            registry.addComponent(entity, TORCH_ANIMATION);
        } else {
            registry.addComponent(entity, GOBLIN_SPRITE);
            registry.addComponent(entity, GOBLIN_ANIMATION);
        }
    }

    static void UpdateVelocity(ecs::Registry& registry)
    {
        // give a random velocity sometimes to the monster
        registry.view<Monster, Transform>().each([&](const ecs::Entity& entity, const Monster&, Transform&) {
            if (std::rand() % 100 == 0) {
                registry.addComponent(
                    entity,
                    Velocity{
                        .x = static_cast<float>(std::rand() % 100 - 50), .y = static_cast<float>(std::rand() % 100 - 50)
                    }
                );
            }
        });
    }
};

#endif // MONSTER_UPDATE_SYSTEM_HPP
