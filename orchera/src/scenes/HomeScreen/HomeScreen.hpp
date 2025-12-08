/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** Game.hpp
*/

#ifndef HOME_SCREEN_HPP
#define HOME_SCREEN_HPP

#include <ECS/Registry.hpp>
#include <Engine/AScene.hpp>
#include <PremadeModules/Rendering/SFML/SFMLEventAwareScene.hpp>
#include <PremadeModules/Rendering/SFML/SFMLRenderingScene.hpp>
#include <SFML/Window/Keyboard.hpp>

#include "PremadeSystems/Render/SFML/DebugDrawSystem.hpp"
#include "PremadeSystems/Render/SFML/DrawButtonsSystem.hpp"
#include "PremadeSystems/Render/SFML/DrawSpritesSystem.hpp"
#include "PremadeSystems/Render/SFML/DrawTextsSystem.hpp"

class HomeScreen final : public engine::AScene, public SFMLRenderingScene, public SFMLEventAwareScene {
  public:
    explicit HomeScreen(const std::string& name) : AScene(name) {}

    void initialize() override;

    void update(ecs::Registry& registry, const double& deltaTime) override;

    void render(ecs::Registry& registry, RenderQueue<SFMLRenderingScene::Request>& requests) override;
    void loadResources(std::unique_ptr<SFMLRenderingScene::ResourcesManagerType>& resourcesManager) override;

    void trigger(const sf::Event& event, ecs::Registry& registry) override;

    void onEnter(ecs::Registry& registry) override;

    void onEnter(ecs::Registry& registry, const AScene& lastScene) override;

    void onExit() override;

    void onExit(ecs::Registry& registry, const AScene& nextScene) override;

  private:
    DrawTextsSystem _drawTextsSystem;
    DrawButtonsSystem _drawButtonsSystem;
    DrawSpritesSystem _drawSpritesSystem;
    DebugDrawSystem _debugDrawSystem;
};

#endif // HOME_SCREEN_HPP
