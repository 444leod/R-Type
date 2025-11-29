/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** Projectile.hpp
*/

#ifndef ARROW_HPP
#define ARROW_HPP

#include <cstdint>

struct Arrow
{
    bool piercing;
    double range;
    std::uint8_t pierce;
    std::int32_t damage;
};

#endif // ARROW_HPP
