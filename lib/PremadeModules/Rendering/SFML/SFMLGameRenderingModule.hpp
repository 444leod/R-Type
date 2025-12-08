/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameRenderingModule
*/

#ifndef SFML_GAME_RENDERING_MODULE_HPP_
#define SFML_GAME_RENDERING_MODULE_HPP_

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <cstdint>
#include <utility>

#include "PremadeModules/Rendering/AGameRenderingModule.hpp"

// #include "PremadeSystems/Event/ButtonClickedSystem.hpp"
// #include "PremadeSystems/Render/DebugDrawSystem.hpp"
// #include "PremadeSystems/Render/DrawButtonsSystem.hpp"
// #include "PremadeSystems/Render/DrawInputsSystem.hpp"
// #include "PremadeSystems/Render/DrawShapeSystem.hpp"
// #include "PremadeSystems/Render/DrawSpritesSystem.hpp"
// #include "PremadeSystems/Render/DrawTextsSystem.hpp"

// #include "Engine/AScene.hpp"
// #include "Engine/Game.hpp"
// #include "Engine/Modules/AGameModule.hpp"
#include "SFMLResourcesManager.hpp"

namespace ecs {
    class Registry;
}

class SFMLGameRenderingModule final : public AGameRenderingModule<sf::RenderWindow, sf::Event, sf::Font, sf::Texture> {
  public:
    SFMLGameRenderingModule(const unsigned int width, const unsigned int height, const std::string& title)
        : AGameRenderingModule<sf::RenderWindow, sf::Event, sf::Font, sf::Texture>(
              title, width, height, std::make_unique<SFMLResourcesManager>()
          )
    {}
    ~SFMLGameRenderingModule() override = default;

    // SFMLGameRenderingModule(const SFMLGameRenderingModule&) = delete;
    // SFMLGameRenderingModule& operator=(const SFMLGameRenderingModule&) = delete;
    // SFMLGameRenderingModule(SFMLGameRenderingModule&&) = delete;
    // SFMLGameRenderingModule& operator=(SFMLGameRenderingModule&&) = delete;

    std::optional<sf::Event> pollEvents() override
    {
        return this->_window.pollEvent();
    }

    bool isWindowClosedEvent(const sf::Event& event) const override
    {
        return event.is<sf::Event::Closed>();
    }

    void beginFrame() override
    {
        this->_window.clear(sf::Color::Black);
    }

    void endFrame() override
    {
        this->_window.display();
    }

    void onTitleChange(const std::string& newTitle) override
    {
        if (this->_window.isOpen())
            this->_window.setTitle(newTitle);
    }

    void onResize(const unsigned int& width, const unsigned int& height) override
    {
        if (this->_window.isOpen())
            this->_window.setSize({width, height});
    }

    void start(engine::AScene&) override
    {
        this->_window.create(sf::VideoMode({this->width(), this->height()}), this->title());
    }

    void stop() override
    {
        if (this->_window.isOpen())
            this->_window.close();
    }

    sf::RenderWindow& target() override
    {
        return this->_window;
    }

  protected:
  private:
    // std::shared_ptr<ASceneRenderingModule> _target;

    // std::string _title;
    // sf::VideoMode _mode;
    sf::RenderWindow _window;
};

#endif /* !SFML_GAME_RENDERING_MODULE_HPP_ */