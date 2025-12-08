/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DrawSpritesSystem
*/

#ifndef DRAW_SPRITES_SYSTEM_HPP_
#define DRAW_SPRITES_SYSTEM_HPP_

#include <SFML/Graphics.hpp>
#include <algorithm>

#include "ECS/Entity.hpp"

#include "PremadeModules/Rendering/AResourcesManager.hpp"

#include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Transform.hpp"

class DrawSpritesSystem final : public SFMLRenderSystem {
  public:
    explicit DrawSpritesSystem() : SFMLRenderSystem("DrawSpritesSystem") {}

    void execute(ecs::Registry& registry, sf::RenderWindow& window, SFMLResourcesManager& manager) override
    {
        auto vec = std::vector<std::tuple<ecs::Entity, Sprite, Transform>>{};

        auto view = registry.view<Sprite, Transform>();
        vec.reserve(view.size());

        view.each([&](const ecs::Entity& entity, Sprite& sprite, const Transform& transform) {
            const auto& tex = manager.getTexture(sprite.texture);
            vec.emplace_back(entity, sprite, transform);
        });

        std::ranges::sort(vec, [](const auto& a, const auto& b) { return std::get<2>(a).z < std::get<2>(b).z; });

        for (const auto& [entity, sprite, transform] : vec) {
            try {
                sf::Sprite sp(manager.getTexture(sprite.texture));
                sp.setScale(sf::Vector2f(sprite.scale.first, sprite.scale.second));
                sp.setOrigin(sf::Vector2f(sprite.origin.first, sprite.origin.second));
                sp.setPosition(sf::Vector2f(transform.x, transform.y));
                sp.setRotation(sf::degrees(transform.rotation));
                if (sprite.textureRect.has_value()) {
                    auto rect = sf::Rect<int>(
                        sf::Vector2i(sprite.textureRect->left, sprite.textureRect->top),
                        sf::Vector2i(sprite.textureRect->width, sprite.textureRect->height)
                    );
                    sp.setTextureRect(rect);
                }
                window.draw(sp);
            } catch (const std::exception& e) {
                std::cerr << "Error drawing sprite for entity " << entity << ": " << e.what() << "\n";
            }
        }
    }

  private:
};

#endif /* !DRAW_SPRITES_SYSTEM_HPP_ */
