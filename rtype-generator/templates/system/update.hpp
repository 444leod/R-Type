/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** {{NAME}}.hpp
*/

#ifndef{{UPPER_NAME } } _HPP
#define{{UPPER_NAME } } _HPP

#include <Engine/Systems/AUpdateSystem.hpp>

class {
    {
        NAME
    }
} System final : public engine::AUpdateSystem{
    public : explicit {{NAME}} System() : AUpdateSystem("{{NAME}}System"){}

    void execute(const double& deltaTime) override{
        // Update logic here
    }

    private :
};

#endif // {{UPPER_NAME}}_HPP
