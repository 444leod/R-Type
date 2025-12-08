/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** {{NAME}}.hpp
*/

#ifndef{{UPPER_NAME } } _HPP
#define{{UPPER_NAME } } _HPP

#include <PremadeSystems/Abstracts/ARenderSystem.hpp>
#include <SFML/Graphics.hpp>

class {
    {
        NAME
    }
} System final : public ARenderSystem{
    public : explicit {{NAME}} System() : ARenderSystem("{{NAME}}System"){}

    void execute(sf::RenderWindow & window) override{
        // Render logic here
    }

    private :
};

#endif // {{UPPER_NAME}}_HPP
