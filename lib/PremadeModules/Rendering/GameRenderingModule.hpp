/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameRenderingModule
*/

#ifndef GAME_RENDERING_MODULE_HPP_
#define GAME_RENDERING_MODULE_HPP_

class ResourcesManager;

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <utility>

#include "PremadeSystems/Event/ButtonClickedSystem.hpp"
#include "PremadeSystems/Render/DebugDrawSystem.hpp"
#include "PremadeSystems/Render/DrawButtonsSystem.hpp"
#include "PremadeSystems/Render/DrawInputsSystem.hpp"
#include "PremadeSystems/Render/DrawShapeSystem.hpp"
#include "PremadeSystems/Render/DrawSpritesSystem.hpp"
#include "PremadeSystems/Render/DrawTextsSystem.hpp"

#include "ASceneRenderingModule.hpp"
#include "Engine/AScene.hpp"
#include "Engine/Game.hpp"
#include "Engine/Modules/AGameModule.hpp"
#include "ResourcesManager.hpp"

namespace ecs {
    class Registry;
}

class GameRenderingModule final : public engine::AGameModule {
  public:
    GameRenderingModule(const std::uint32_t& width, const std::uint32_t& height, std::string title)
        : _title(std::move(title)), _mode(sf::Vector2u(width, height)), _spritesSystem(_resourcesManager),
          _textsSystem(_resourcesManager), _buttonSystem(_resourcesManager), _inputSystem(_resourcesManager)
    {}
    ~GameRenderingModule() override = default;

    GameRenderingModule(const GameRenderingModule&) = delete;
    GameRenderingModule& operator=(const GameRenderingModule&) = delete;
    GameRenderingModule(GameRenderingModule&&) = delete;
    GameRenderingModule& operator=(GameRenderingModule&&) = delete;

    void start(engine::AScene&) override
    {
        this->_window.create(this->_mode, this->_title);
    }

    void refresh(engine::AScene& scene) override
    {
        this->_target = scene.getModule<ASceneRenderingModule>();
        if (this->_target == nullptr)
            return;
    }

    void stop() override
    {
        this->_window.close();
    }

    void update(ecs::Registry& registry) override
    {
        while (auto event = this->_window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                engine::RestrictedGame::Instance().stop();
                return;
            }
            _buttonClickedSystem.execute(registry, *event);
            if (this->_target == nullptr)
                continue;

            this->_target->trigger(*event);
        }

        this->_window.clear();
        // TODO: Should find a cool way of letting the user decide on the ordering of those.
        this->_spritesSystem.execute(registry, this->_window);
        this->_textsSystem.execute(registry, this->_window);
        this->_buttonSystem.execute(registry, this->_window);
        this->_inputSystem.execute(registry, this->_window);
        // this->_debugDrawSystem.execute(registry, this->_window);
        this->_shapeSystem.execute(registry, this->_window);
        // Execute additional scene systems
        if (this->_target != nullptr)
            this->_target->executeSystems(registry, this->_window);
        this->_window.display();
    }

  protected:
  private:
    ResourcesManager _resourcesManager;

    std::shared_ptr<ASceneRenderingModule> _target;

    std::string _title;
    sf::VideoMode _mode;
    sf::RenderWindow _window;

    DrawSpritesSystem _spritesSystem;
    DrawTextsSystem _textsSystem;
    DrawInputsSystem _inputSystem;
    DebugDrawSystem _debugDrawSystem;
    DrawButtonsSystem _buttonSystem;
    DrawShapeSystem _shapeSystem;

    ButtonClickedSystem _buttonClickedSystem;
};

#endif /* !GAME_RENDERING_MODULE_HPP_ */