/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DrawTextsSystem
*/

#ifndef DRAW_TEXTS_SYSTEM_HPP_
#define DRAW_TEXTS_SYSTEM_HPP_

#include <SFML/Graphics.hpp>

#include "ECS/Entity.hpp"

#include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

#include "PremadeComponents/Displayable/Text.hpp"
#include "PremadeComponents/WorldTransform.hpp"

class DrawTextsSystem final : public SFMLRenderSystem {
  public:
    explicit DrawTextsSystem() : SFMLRenderSystem("DrawTextsSystem") {}

    void execute(ecs::Registry& registry, RenderQueue<SFMLRenderSystem::Request>& requestBuffer) override
    {
        registry.view<WorldTransform, Text>().each(
            [&](const ecs::Entity&, const WorldTransform& transform, const Text& text) {
                Request req;
                req.data = static_cast<const void*>(&text);
                req.worldTransform = &transform;
                auto zIndex = static_cast<uint64_t>(transform.z);
                auto yPos = static_cast<uint64_t>(transform.y);

                std::uint64_t layer = 0;
                req.sortKey |= (layer << 56);
                req.sortKey |= (zIndex << 40);
                req.sortKey |= yPos;

                req.renderFn = [](const void* data,
                                  sf::RenderWindow& window,
                                  const WorldTransform* transform,
                                  AResourcesManager<sf::Font, sf::Texture>& manager) {
                    const auto& text = *static_cast<const Text*>(data);
                    sf::Text label(manager.getFont(text.font), text.message, text.fontSize);
                    label.setPosition(sf::Vector2f(transform->x, transform->y));
                    label.setFillColor(sf::Color(text.color.r, text.color.g, text.color.b, text.color.a));
                    window.draw(label);
                };

                requestBuffer.push(req);

                // sf::Text textObj(manager.getFont(text.font), text.message, text.fontSize);
                // textObj.setPosition(sf::Vector2f(transform.x, transform.y));
                // textObj.setFillColor(sf::Color(text.color.r, text.color.g, text.color.b, text.color.a));
                // window.draw(textObj);
            }
        );
    }

  private:
};

#endif /* !DRAW_TEXTS_SYSTEM_HPP_ */
