/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** InputActivateSystem.hpp
*/

#ifndef INPUTEVENTSYSTEM_HPP
#define INPUTEVENTSYSTEM_HPP

#include <PremadeComponents/Transform.hpp>

#include "PremadeSystems/Event/SFML/SFMLEventSystem.hpp"

#include "PremadeComponents/Displayable/Input.hpp"

class InputActivateSystem final : public SFMLEventSystem {
  public:
    explicit InputActivateSystem() : SFMLEventSystem("InputActivateSystem") {}

    void execute(ecs::Registry& registry, sf::Event& event) override
    {
        registry.view<Input, Transform>().each([&](Input& input, const Transform& transform) {
            if (input.disabled) {
                input.active = false;
                return;
            }
            if (!event.is<sf::Event::MouseButtonPressed>())
                return;
            const auto& mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
            input.active =
                mouseEvent->position.x >= transform.x && mouseEvent->position.x <= transform.x + input.box.width
                && mouseEvent->position.y >= transform.y && mouseEvent->position.y <= transform.y + input.box.height;
        });
    }
};

#endif // INPUTEVENTSYSTEM_HPP
