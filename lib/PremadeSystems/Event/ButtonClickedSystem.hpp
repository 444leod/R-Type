/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** ButtonClickedSystemSystem.hpp
*/

#ifndef BUTTON_CLICKED_SYSTEM_HPP
#define BUTTON_CLICKED_SYSTEM_HPP

#include "PremadeSystems/Abstracts/AEventSystem.hpp"

#include "PremadeComponents/Displayable/Button.hpp"
#include "PremadeComponents/Transform.hpp"

class ButtonClickedSystem final : public AEventSystem
{
  public:
    explicit ButtonClickedSystem() : AEventSystem("ButtonClickedSystem") {}

    void execute(ecs::Registry& registry, sf::Event& event) override
    {
        if (!event.is<sf::Event::MouseButtonPressed>())
            return;
        const auto& mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
        if (mouseEvent->button != sf::Mouse::Button::Left)
            return;

        registry.view<Transform, Button>().each(
            [&](const Transform& transform, const Button& button)
            {
                auto& [shape, onClick, text] = button;
                auto& [x, y, z, rotation] = transform;

                if (std::holds_alternative<shape::Rectangle>(shape))
                {
                    auto [width, height, fillColor, outlineColor, outlineThickness] = std::get<shape::Rectangle>(shape);

                    if (mouseEvent->position.x < x || mouseEvent->position.x > x + width)
                        return;

                    if (mouseEvent->position.y < y || mouseEvent->position.y > y + height)
                        return;
                }
                else
                {
                    const auto sp = std::get<Sprite>(shape);

                    if (!sp.textureRect.has_value())
                        return;

                    auto texRect = sp.textureRect.value();
                    texRect.width *= sp.scale.first;
                    texRect.height *= sp.scale.second;

                    if (mouseEvent->position.x < x || mouseEvent->position.x > x + texRect.width)
                        return;
                    if (mouseEvent->position.y < y || mouseEvent->position.y > y + texRect.height)
                        return;
                }

                onClick();
            });
    }
};

#endif // BUTTON_CLICKED_SYSTEM_HPP
