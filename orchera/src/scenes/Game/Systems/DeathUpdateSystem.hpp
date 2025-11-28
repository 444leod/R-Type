/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** DeathUpdateSystem.hpp
*/

#ifndef DEATH_UPDATE_SYSTEM_HPP
#define DEATH_UPDATE_SYSTEM_HPP

#include <Engine/Systems/AUpdateSystem.hpp>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Hitbox.hpp"
#include "PremadeComponents/Tags/Debug.hpp"

#include "../../../Components/Health.hpp"
#include "../../../Components/Monster.hpp"
#include "../../../Components/Player.hpp"

#include "Config.hpp"

const Sprite explosionSprite{.texture = "assets/orchera/explosion.png", .scale = {0.8, 0.8}, .origin = {128 / 2, 128 / 2}, .textureRect = IntRect{0, 0, 128, 128}};

const Animation explosionAnimation{.elapsedTime = 0,
    .frameSize = {128, 128},
    .frameDuration = 0.1f,
    .frameCount = 12,
    .loop = false,
    .currentFrame = 0,
    .onEnd = [](ecs::Entity entity)
    {
        // to modify.
    }};

class DeathUpdateSystem final : public engine::AUpdateSystem
{
  public:
    DeathUpdateSystem() : AUpdateSystem("DeathUpdateSystem") {}

    void execute(ecs::Registry& registry, const double& deltaTme) override
    {
        registry.view<Health>().each(
            [&](const ecs::Entity& entity, Health& health)
            {
                if (health.health <= 0)
                {
                    if (registry.has_any_of<Monster>(entity))
                    {
                        // registry.removeComponent<Hitbox>(entity);
                        registry.get<Hitbox>(entity).shape = shape::Circle{.radius = 0};
                        registry.removeComponent<Monster>(entity);
                        registry.removeComponent<Health>(entity);
                        registry.removeComponent<Sprite>(entity);
                        registry.removeComponent<Debug>(entity);
                        registry.addComponent<Sprite>(entity, explosionSprite);

                        auto& anim = registry.addComponent(entity, explosionAnimation);
                        anim.onEnd = [this, entity, &registry](ecs::Entity) { registry.remove(entity); };
                    }
                    else if (registry.has_any_of<Player>(entity))
                    {
                        engine::RestrictedGame::instance().stop();
                    }
                }
            });
    }

  private:
};

#endif // DEATH_UPDATE_SYSTEM_HPP
