/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** Hitbox.hpp
*/

#ifndef HITBOX_HPP
#define HITBOX_HPP

#include "Shapes/Circle.hpp"
#include "Shapes/Rectangle.hpp"

#include <variant>

struct Hitbox
{
    std::variant<shape::Rectangle, shape::Circle> shape;
};

#endif // HITBOX_HPP
