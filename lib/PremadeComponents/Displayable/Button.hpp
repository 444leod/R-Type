/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** Button.hpp
*/

#ifndef BUTTON_HPP
#define BUTTON_HPP

#include <functional>
#include <variant>

#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Displayable/Text.hpp"
#include "PremadeComponents/Shapes/Rectangle.hpp"

struct Button {
    std::variant<Sprite, shape::Rectangle> shape;
    std::optional<Text> label = std::nullopt;
};

#endif // BUTTON_HPP
