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

#include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/WorldTransform.hpp"

class DrawSpritesSystem final : public SFMLRenderSystem {
  public:
    explicit DrawSpritesSystem() : SFMLRenderSystem("DrawSpritesSystem") {}

    void execute(ecs::Registry& registry, RenderQueue<SFMLRenderSystem::Request>& requestBuffer) override
    {
        auto vec = std::vector<std::tuple<ecs::Entity, Sprite, WorldTransform>>{};

        auto view = registry.view<Sprite, WorldTransform>();
        vec.reserve(view.size());

        view.each([&](const ecs::Entity&, Sprite& sprite, const WorldTransform& transform) {
            Request req;
            req.data = static_cast<const void*>(&sprite);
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
                const auto& sprite = *static_cast<const Sprite*>(data);

                const auto tex = manager.getTexture(sprite.texture);

                sf::Sprite sp(tex);
                sp.setScale(sf::Vector2f(sprite.scale.first, sprite.scale.second));
                sp.setOrigin(sf::Vector2f(sprite.origin.first, sprite.origin.second));
                sp.setPosition(sf::Vector2f(transform->x, transform->y));
                sp.setRotation(sf::degrees(transform->rotation));
                if (sprite.textureRect.has_value()) {
                    auto rect = sf::Rect<int>(
                        sf::Vector2i(sprite.textureRect->left, sprite.textureRect->top),
                        sf::Vector2i(sprite.textureRect->width, sprite.textureRect->height) // NOLINT
                    );
                    sp.setTextureRect(rect);
                }
                window.draw(sp);
            };
            requestBuffer.push(req);
        });
    }

  private:
};

#endif /* !DRAW_SPRITES_SYSTEM_HPP_ */
