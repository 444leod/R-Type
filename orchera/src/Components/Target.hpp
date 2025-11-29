/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** Target.hpp
*/

#ifndef TARGET_HPP
#define TARGET_HPP

#include <ECS/Entity.hpp>
#include <cstdint>

struct Target {
    ecs::Entity target;
    enum class State : std::uint8_t { IDLE, MOVING, ATTACKING } state;
};

#endif // TARGET_HPP
