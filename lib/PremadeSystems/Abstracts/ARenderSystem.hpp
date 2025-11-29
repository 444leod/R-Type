/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ARenderSystem
*/

#ifndef LIB_PREMADE_SYSTEMS_ABSTRACTS_ARENDERSYSTEM_HPP_
#define LIB_PREMADE_SYSTEMS_ABSTRACTS_ARENDERSYSTEM_HPP_

#include <Engine/Systems/ASystem.hpp>
#include <SFML/Graphics.hpp>

// #include "PremadeModules/Rendering/ASceneRenderingModule.hpp"
// #include "PremadeModules/Rendering/GameRenderingModule.hpp"

class ARenderSystem : public engine::ASystem {
  public:
    explicit ARenderSystem(const std::string& name) : ASystem(name) {}

    /**
     * @brief Execute a 'render' system's logic
     * @param window The window to render to
     */
    virtual void execute(ecs::Registry& registry, sf::RenderWindow& window) = 0;
};

#endif // LIB_PREMADE_SYSTEMS_ABSTRACTS_ARENDERSYSTEM_HPP_