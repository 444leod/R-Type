/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DebugDrawSystem
*/

#ifndef DEBUG_DRAW_SYSTEM_HPP_
#define DEBUG_DRAW_SYSTEM_HPP_

#include <cstdint>

#include "ECS/Entity.hpp"

#include "PremadeModules/Rendering/AResourcesManager.hpp"
#include "PremadeModules/Rendering/SFML/SFMLResourcesManager.hpp"

#include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

#include "PremadeComponents/Hitbox.hpp"
#include "PremadeComponents/Tags/Debug.hpp"
#include "PremadeComponents/WorldTransform.hpp"

class DebugDrawSystem final : public SFMLRenderSystem {
  public:
    DebugDrawSystem() : SFMLRenderSystem("DebugDrawSystem") {}

    void execute(ecs::Registry& registry, RenderQueue<SFMLRenderSystem::Request>& requestBuffer) override
    {

        auto view = registry.view<Debug, Hitbox, WorldTransform>();

        view.each([&](const ecs::Entity&, const Debug&, const Hitbox& hitbox, const WorldTransform& transform) {
            SFMLRenderSystem::Request req;

            std::uint64_t layer = 0;
            auto zIndex = static_cast<uint64_t>(transform.z);
            auto yPos = static_cast<uint64_t>(transform.y);

            req.sortKey |= (layer << 56);
            req.sortKey |= (zIndex << 40);
            req.sortKey |= yPos;

            req.worldTransform = &transform;
            if (std::holds_alternative<shape::Rectangle>(hitbox.shape)) {

                const auto& shape = std::get<shape::Rectangle>(hitbox.shape);
                req.data = &shape;
                req.renderFn = [](const void* data,
                                  sf::RenderWindow& window,
                                  const WorldTransform* transform,
                                  AResourcesManager<sf::Font, sf::Texture>&) {
                    const auto& rect = *static_cast<const shape::Rectangle*>(data);
                    const auto& [width, height, fillColor, outlineColor, outlineThickness] = rect;
                    sf::RectangleShape shape(sf::Vector2f(width, height));
                    shape.setPosition(sf::Vector2f(transform->x + width / 2, transform->y + height / 2));
                    shape.setFillColor(sf::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
                    shape.setOutlineColor(sf::Color(outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a));
                    shape.setOutlineThickness(outlineThickness);
                    shape.setRotation(sf::degrees(transform->rotation));
                    shape.setOrigin(sf::Vector2f(width / 2, height / 2));
                    window.draw(shape);
                };

            } else if (std::holds_alternative<shape::Circle>(hitbox.shape)) {

                const auto& shape = std::get<shape::Circle>(hitbox.shape);

                req.data = &shape;
                req.renderFn = [](const void* data,
                                  sf::RenderWindow& window,
                                  const WorldTransform* transform,
                                  AResourcesManager<sf::Font, sf::Texture>&) {
                    const auto& [radius, fillColor, outlineColor, outlineThickness] =
                        *static_cast<const shape::Circle*>(data);

                    sf::CircleShape shape(radius);
                    shape.setPosition(sf::Vector2f(transform->x, transform->y));
                    shape.setFillColor(sf::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
                    shape.setOutlineColor(sf::Color(outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a));
                    shape.setOutlineThickness(outlineThickness);
                    shape.setOrigin(sf::Vector2f(radius, radius));
                    window.draw(shape);
                };
            }

            requestBuffer.push(req);
        });
    }

  private:
};

#endif /* !DEBUG_DRAW_SYSTEM_HPP_ */