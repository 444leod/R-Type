/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** AEventSystem.hpp
*/

#ifndef SFMLEVENTSYSTEM_HPP
#define SFMLEVENTSYSTEM_HPP

#include <Engine/Systems/ASystem.hpp>
#include <SFML/Graphics.hpp>

#include "PremadeSystems/Event/AEventSystem.hpp"

class SFMLEventSystem : public AEventSystem<sf::Event> {
  public:
    explicit SFMLEventSystem(const std::string& name) : AEventSystem<sf::Event>(name) {}
};

#endif // SFMLEVENTSYSTEM_HPP