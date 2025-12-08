/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** HealthRenderingSystem.hpp
*/

#ifndef HEALTH_RENDERING_SYSTEM_HPP
#define HEALTH_RENDERING_SYSTEM_HPP

#include <SFML/System/Vector2.hpp>

#include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

#include "PremadeComponents/WorldTransform.hpp"

#include "../../../Components/Health.hpp"

class HealthRenderingSystem final : public SFMLRenderSystem {
  public:
    HealthRenderingSystem() : SFMLRenderSystem("HealthRenderingSystem") {}

    void execute(ecs::Registry& registry, RenderQueue<Request>& requests) override
    {
        registry.view<WorldTransform, Health>().each([&](const ecs::Entity&,
                                                         const WorldTransform& transform,
                                                         const Health& health) {
            if (health.health <= 0)
                return;

            Request req;
            std::uint64_t layer = 0;
            auto zIndex = static_cast<uint64_t>(transform.z);
            auto yPos = static_cast<uint64_t>(transform.y);

            req.sortKey |= (layer << 56);
            req.sortKey |= (zIndex << 40);
            req.sortKey |= yPos;

            req.worldTransform = &transform;
            req.data = static_cast<const void*>(&health);

            req.renderFn = [](const void* data,
                              sf::RenderWindow& window,
                              const WorldTransform* transform,
                              AResourcesManager<sf::Font, sf::Texture>&) {
                const auto& health = *static_cast<const Health*>(data);
                constexpr float BAR_WIDTH = 40.0f;
                constexpr float BAR_HEIGHT = 4.0f;

                sf::RectangleShape shape(sf::Vector2f(BAR_WIDTH, BAR_HEIGHT));

                shape.setPosition(sf::Vector2f(transform->x, transform->y - 20));
                shape.setFillColor(sf::Color::Red);
                shape.setOrigin(sf::Vector2f(BAR_WIDTH / 2, BAR_HEIGHT / 2));
                window.draw(shape);
                const float healthPercentage = static_cast<float>(health.health) / static_cast<float>(health.maxHealth);

                shape.setSize(sf::Vector2f(BAR_WIDTH * healthPercentage, BAR_HEIGHT));
                shape.setFillColor(sf::Color::Green);
                window.draw(shape);
            };
            requests.push(req);
        });
    }

  private:
};

#endif // HEALTH_RENDERING_SYSTEM_HPP
