/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** PlayerUpdateSystem.hpp
*/

#ifndef PLAYER_UPDATE_SYSTEM_HPP
#define PLAYER_UPDATE_SYSTEM_HPP

#include <PremadeSystems/Update/AUpdateSystem.hpp>
#include <cmath>
#include <limits>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Transform.hpp"
#include "PremadeComponents/Velocity.hpp"

#include "Components/Monster.hpp"
#include "Components/Target.hpp"

class PlayerUpdateSystem final : public engine::AUpdateSystem {
  public:
    explicit PlayerUpdateSystem(const ecs::Entity& player) : AUpdateSystem("PlayerUpdateSystem"), _player(player) {}

    void execute(ecs::Registry& registry, const double&) final
    {
        updateAnimation(registry);
        attack(registry);
    }

  private:
    ecs::Entity _player;

    void attack(ecs::Registry& registry) const
    {
        if (!registry.has_any_of<Target>(_player)) {
            registry.addComponent(_player, Target{});
        }

        auto& target = registry.get<Target>(_player);
        const auto& velocity = registry.get<Velocity>(_player);

        bool isMoving = (velocity.x != 0 || velocity.y != 0);

        switch (target.state) {

        case Target::State::MOVING:
            if (!isMoving) {
                target.state = Target::State::IDLE;
                [[fallthrough]];
            } else {
                break;
            }

        case Target::State::IDLE:
            if (isMoving) {
                target.state = Target::State::MOVING;
                target.target = ecs::Entity{};
                break;
            }
            {
                const auto [px, py, pz, prot] = registry.get<Transform>(_player);

                double minDistanceSq = std::numeric_limits<double>::max();
                auto bestCandidate = ecs::Entity{};
                bool found = false;

                for (const auto& [monsterEntity, _, monsterPos] : registry.view<Monster, Transform>().each()) {
                    double dx = px - monsterPos.x;
                    double dy = py - monsterPos.y;
                    double distSq = dx * dx + dy * dy;

                    if (distSq < minDistanceSq) {
                        minDistanceSq = distSq;
                        bestCandidate = monsterEntity;
                        found = true;
                    }
                }

                if (found) {
                    target.state = Target::State::ATTACKING;
                    target.target = bestCandidate;
                    [[fallthrough]];
                } else {
                    break;
                }
            }

        case Target::State::ATTACKING:
            if (isMoving) {
                target.state = Target::State::MOVING;
                target.target = ecs::Entity{};
                break;
            }

            if (!registry.has_any_of<Monster>(target.target)) {
                target.state = Target::State::IDLE;
                target.target = ecs::Entity{};
                break;
            }

            break;

        default:
            break;
        }
    }

    void updateAnimation(ecs::Registry& registry) const
    {
        if (!registry.has_any_of<Animation>(_player)) {
            auto& sp = registry.get<Sprite>(_player);
            sp.textureRect = IntRect{.left = 0, .top = 0, .width = 192, .height = 192};
            sp.texture = "assets/orchera/Factions/Knights/Troops/Archer/Red/Archer_Red.png";
            registry.addComponent(
                _player,
                Animation{
                    .elapsedTime = 0,
                    .frameSize = {192, 192},
                    .frameDuration = .20f,
                    .frameCount = 6,
                    .loop = true,
                    .currentFrame = 0,
                }
            );
        }
    }
};

#endif // PLAYER_UPDATE_SYSTEM_HPP