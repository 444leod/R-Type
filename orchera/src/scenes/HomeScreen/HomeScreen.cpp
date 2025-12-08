/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** Game.cpp
*/

#include "HomeScreen.hpp"

#include <Engine/RestrictedGame.hpp>
#include <Engine/SceneManager.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

#include "PremadeComponents/Displayable/Button.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Displayable/Text.hpp"
#include "PremadeComponents/Transform.hpp"

void HomeScreen::initialize() {}

void HomeScreen::loadResources(std::unique_ptr<SFMLRenderingScene::ResourcesManagerType>& resourcesManager)
{
    resourcesManager->loadTexture("home_bg", "assets/orchera/background.png");
    resourcesManager->loadTexture("button1", "assets/orchera/UI/Buttons/Button_Blue_3Slides.png");
}

void HomeScreen::update(ecs::Registry&, const double&) {}

void HomeScreen::onEnter(ecs::Registry& registry)
{
    registry.clear();

    const auto background = registry.create();
    registry.addComponent<Transform>(background, Transform{.x = 0, .y = 0, .z = 0});
    registry.addComponent<WorldTransform>(background, WorldTransform{.x = 0, .y = 0, .z = 0, .rotation = 0});
    registry.addComponent<Sprite>(background, Sprite("home_bg", {1.5f, 1.5f}));

    const auto start = registry.create();
    registry.addComponent<Transform>(start, Transform{.x = 20, .y = 500, .z = 0});
    registry.addComponent<WorldTransform>(start, WorldTransform{.x = 20, .y = 500, .z = 0, .rotation = 0});
    registry.addComponent<Button>(
        start,
        Button{
            .shape = Sprite{.texture = "button1", .scale = {2.85, 2}},
            .label = Text{.font = "arial", .message = "Start", .fontSize = 40, .color = Color{255, 255, 255, 255}}
        }
    );

    registry.addComponent<Text>(
        start, Text{.font = "arial", .message = "Start", .fontSize = 40, .color = Color{255, 255, 255, 255}}
    );

    const auto options = registry.create();
    registry.addComponent<Transform>(options, Transform{.x = 20, .y = 650, .z = 0});
    registry.addComponent<WorldTransform>(options, WorldTransform{.x = 20, .y = 650, .z = 0, .rotation = 0});
    registry.addComponent<Button>(
        options,
        Button{
            .shape = Sprite{.texture = "button1", .scale = {2.85, 2}},
            .label = Text{.font = "arial", .message = "Options", .fontSize = 40, .color = Color{255, 255, 255, 255}}
        }
    );

    const auto quit = registry.create();
    registry.addComponent<Transform>(quit, Transform{.x = 20, .y = 800, .z = 0});
    registry.addComponent<WorldTransform>(quit, WorldTransform{.x = 20, .y = 800, .z = 0, .rotation = 0});
    registry.addComponent<Button>(
        quit,
        Button{
            .shape = Sprite{.texture = "button1", .scale = {2.85, 2}},
            .label = Text{.font = "arial", .message = "Quit", .fontSize = 40, .color = Color{255, 255, 255, 255}}
        }
    );
}

void HomeScreen::render(ecs::Registry& registry, RenderQueue<SFMLRenderingScene::Request>& requests)
{
    _drawTextsSystem.execute(registry, requests);
    _drawButtonsSystem.execute(registry, requests);
    _drawSpritesSystem.execute(registry, requests);
    _debugDrawSystem.execute(registry, requests);
}

void HomeScreen::trigger(const sf::Event&, ecs::Registry&) {}

void HomeScreen::onEnter(ecs::Registry& registry, const AScene&)
{
    registry.clear();
}

void HomeScreen::onExit() {}

void HomeScreen::onExit(ecs::Registry& registry, const AScene& nextScene) {}