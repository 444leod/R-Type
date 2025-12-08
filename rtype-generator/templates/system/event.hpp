/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** {{NAME}}.hpp
*/

#ifndef{{UPPER_NAME } } _HPP
#define{{UPPER_NAME } } _HPP

#include <PremadeSystems/Abstracts/AEventSystem.hpp>
#include <SFML/Window/Event.hpp>

class {
    {
        NAME
    }
} System final : public AEventSystem{
    public : explicit {{NAME}} System() : AEventSystem("{{NAME}}System"){}

    void execute(sf::Event & event) override{
        // Event handling logic here
    }

    private :
};

#endif // {{UPPER_NAME}}_HPP
