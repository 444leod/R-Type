/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DrawButtonsSystem
*/

#ifndef DRAW_BUTTONS_SYSTEM_HPP_
#define DRAW_BUTTONS_SYSTEM_HPP_

#include <SFML/Graphics/RectangleShape.hpp>

#include "ECS/Entity.hpp"

#include "PremadeModules/Rendering/AResourcesManager.hpp"

#include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

#include "PremadeComponents/Displayable/Button.hpp"
#include "PremadeComponents/Transform.hpp"

#include "Utils/IntRect.hpp"

class DrawButtonsSystem final : public SFMLRenderSystem {
  public:
    explicit DrawButtonsSystem() : SFMLRenderSystem("DrawButtonsSystem") {}

    void execute(ecs::Registry& registry, RenderQueue<SFMLRenderSystem::Request>& requestBuffer) override
    {
        sf::RectangleShape rectangle;
        registry.view<Button, WorldTransform>().each(
            [&](const ecs::Entity&, Button& button, const WorldTransform& transform) {
                auto& [shape, text] = button;
                // const auto& [x, y, z, rotation] = transform;

                SFMLRenderSystem::Request req;

                std::uint64_t layer = 0;
                auto zIndex = static_cast<uint64_t>(transform.z);
                auto yPos = static_cast<uint64_t>(transform.y);

                req.sortKey |= (layer << 56);
                req.sortKey |= (zIndex << 40);
                req.sortKey |= yPos;

                req.worldTransform = &transform;
                req.data = static_cast<const void*>(&button);

                float shapeWidth = 0;
                float shapeHeight = 0;

                if (std::holds_alternative<shape::Rectangle>(shape)) {
                    req.renderFn = [](const void* data,
                                      sf::RenderWindow& window,
                                      const WorldTransform* transform,
                                      AResourcesManager<sf::Font, sf::Texture>& manager) {
                        const auto& button = *static_cast<const Button*>(data);
                        const auto& [shape, text] = button;

                        auto [width, height, fillColor, outlineColor, outlineThickness] =
                            std::get<shape::Rectangle>(button.shape);

                        sf::RectangleShape rectangle;

                        rectangle.setSize({width, height});
                        rectangle.setPosition(sf::Vector2f(transform->x, transform->y));
                        rectangle.setFillColor(sf::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
                        rectangle.setOutlineColor(
                            sf::Color(outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a)
                        );
                        rectangle.setOutlineThickness(outlineThickness);

                        const float shapeWidth = width;
                        const float shapeHeight = height;

                        window.draw(rectangle);

                        if (!text.has_value())
                            return;

                        sf::Text label(manager.getFont(text->font), text->message, text->fontSize);
                        label.setPosition(
                            sf::Vector2f(
                                transform->x + shapeWidth / 2 - label.getGlobalBounds().size.x / 2,
                                transform->y + shapeHeight / 2 / 2 - label.getGlobalBounds().size.y / 2
                            )
                        );
                        label.setFillColor(sf::Color(text->color.r, text->color.g, text->color.b));

                        window.draw(label);
                    };

                } else {
                    req.renderFn = [](const void* data,
                                      sf::RenderWindow& window,
                                      const WorldTransform* transform,
                                      AResourcesManager<sf::Font, sf::Texture>& manager) {
                        const auto& button = *static_cast<const Button*>(data);
                        const auto& [shape, text] = button;

                        const auto& sp = std::get<Sprite>(button.shape);
                        const auto tex = manager.getTexture(sp.texture);

                        IntRect defaultRect{
                            .left = 0,
                            .top = 0,
                            .width = static_cast<unsigned int>(static_cast<int>(tex.getSize().x)),
                            .height = static_cast<unsigned int>(static_cast<int>(tex.getSize().y))
                        };
                        const IntRect& rect = sp.textureRect.has_value() ? *(sp.textureRect) : defaultRect;

                        sf::Sprite sprite(
                            tex,
                            sf::Rect<int>(
                                sf::Vector2i(rect.top, rect.left), sf::Vector2i(rect.width, rect.height) // NOLINT
                            )
                        );
                        sprite.setScale(sf::Vector2f(sp.scale.first, sp.scale.second));
                        sprite.setPosition(sf::Vector2f(transform->x, transform->y));

                        const float shapeHeight = sprite.getGlobalBounds().size.y;
                        const float shapeWidth = sprite.getGlobalBounds().size.x;

                        window.draw(sprite);

                        sf::RectangleShape rectangle;
                        rectangle.setSize({shapeWidth, shapeHeight});
                        rectangle.setPosition(sf::Vector2f(transform->x, transform->y));
                        rectangle.setFillColor(sf::Color(0, 0, 0, 0));
                        rectangle.setOutlineColor(sf::Color::White);
                        rectangle.setOutlineThickness(2.0f);

                        window.draw(rectangle);

                        if (!text.has_value())
                            return;

                        sf::Text label(manager.getFont(text->font), text->message, text->fontSize);
                        label.setPosition(
                            sf::Vector2f(
                                transform->x + shapeWidth / 2 - label.getGlobalBounds().size.x / 2,
                                transform->y + shapeHeight / 2 / 2 - label.getGlobalBounds().size.y / 2
                            )
                        );
                        label.setFillColor(sf::Color(text->color.r, text->color.g, text->color.b));

                        window.draw(label);
                    };
                }
                requestBuffer.push(req);
            }
        );
    }
};

#endif /* !DRAW_BUTTONS_SYSTEM_HPP_ */
