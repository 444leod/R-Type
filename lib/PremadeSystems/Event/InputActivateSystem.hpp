/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** InputActivateSystem.hpp
*/

#ifndef INPUTEVENTSYSTEM_HPP
#define INPUTEVENTSYSTEM_HPP

#include "PremadeComponents/Displayable/Input.hpp"

#include <PremadeComponents/Transform.hpp>
#include <PremadeSystems/Abstracts/AEventSystem.hpp>

class InputActivateSystem final : public AEventSystem
{
  public:
    explicit InputActivateSystem() : AEventSystem("InputActivateSystem") {}

    void execute(ecs::Registry& registry, sf::Event& event) override
    {
        registry.view<Input, Transform>().each(
            [&](Input& input, const Transform& transform)
            {
                if (input.disabled)
                {
                    input.active = false;
                    return;
                }
                if (!event.is<sf::Event::MouseButtonPressed>())
                    return;
                auto mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                if (mouseEvent->position.x < transform.x || mouseEvent->position.x > transform.x + input.box.width || mouseEvent->position.y < transform.y || mouseEvent->position.y > transform.y + input.box.height)
                    input.active = false;
                else
                    input.active = true;
            });
    }
};

#endif // INPUTEVENTSYSTEM_HPP
