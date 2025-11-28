/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** PlayerUpdateSystem.hpp
*/

#ifndef PLAYER_UPDATE_SYSTEM_HPP
#define PLAYER_UPDATE_SYSTEM_HPP

#include <Engine/Systems/AUpdateSystem.hpp>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/Velocity.hpp"

#include "../../../Components/Monster.hpp"
#include "../../../Components/Target.hpp"

#include "Config.hpp"

#include <cmath>

class PlayerUpdateSystem final : public engine::AUpdateSystem
{
  public:
    explicit PlayerUpdateSystem(const ecs::Entity& player) : AUpdateSystem("PlayerUpdateSystem"), player(player) {}

    void execute(ecs::Registry& registry, const double& deltaTime) override
    {
        updateAnimation(registry);
        attack(registry);
    }

  private:
    ecs::Entity player;

    void attack(ecs::Registry& registry)
    {
        const auto velocity = registry.get<Velocity>(player);
        if (velocity.x != 0 || velocity.y != 0)
        {
            registry.removeComponent<Target>(player);
            return;
        }

        const auto [x, y, z, rotation] = registry.get<Transform>(player);
        std::optional<std::pair<ecs::Entity, double>> target = std::nullopt;
        for (const auto& [monster, _, monsterPos] : registry.view<Monster, Transform>().each())
        {
            if (!target.has_value())
            {
                target = {monster, std::sqrt(std::pow(x - monsterPos.x, 2) + std::pow(y - monsterPos.y, 2))};
                continue;
            }
            const auto dist = std::sqrt(std::pow(x - monsterPos.x, 2) + std::pow(y - monsterPos.y, 2));
            if (dist < target->second)
                target = {monster, dist};
        }
        if (target.has_value())
        {
            registry.addComponent(player, Target{target->first});
        }
    }

    void updateAnimation(ecs::Registry& registry)
    {
        if (!registry.has_any_of<Animation>(player))
        {
            auto& sp = registry.get<Sprite>(player);
            sp.textureRect = IntRect{0, 0, 192, 192};
            sp.texture = "assets/orchera/Factions/Knights/Troops/Archer/Red/Archer_Red.png";
            registry.addComponent(player, Animation{.elapsedTime = 0, .frameSize = {192, 192}, .frameDuration = .20f, .frameCount = 6, .loop = true, .currentFrame = 0, .onEnd = [](ecs::Entity) {}});
        }
    }
};

#endif // PLAYER_UPDATE_SYSTEM_HPP
