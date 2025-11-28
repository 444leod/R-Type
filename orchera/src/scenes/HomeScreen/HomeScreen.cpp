/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** Game.cpp
*/

#include <iostream>

#include "HomeScreen.hpp"

#include <Engine/RestrictedGame.hpp>
#include <Engine/SceneManager.hpp>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Button.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/Displayable/Text.hpp"
#include "PremadeComponents/Transform.hpp"

#include "PremadeModules/Rendering/ASceneRenderingModule.hpp"

#include "Config.hpp"
#include <set>

void HomeScreen::initialize() {}

void HomeScreen::update(ecs::Registry&, const double&) {}

void HomeScreen::onEnter(ecs::Registry& registry)
{
    registry.clear();

    const auto background = registry.create();
    registry.addComponent<Transform>(background, Transform{.x = 0, .y = 0, .z = -1});
    registry.addComponent<Sprite>(background, Sprite("./assets/orchera/background.png", {1.5f, 1.5f}));

    const auto start = registry.create();
    registry.addComponent<Transform>(start, Transform{.x = 20, .y = 500, .z = 0});
    registry.addComponent<Button>(start, Button{.shape = Sprite{"assets/orchera/UI/Buttons/Button_Blue_3Slides.png", {2.85, 2}},
                                             .onClick = [&]() { engine::RestrictedGame::instance().scenes().load("game"); },
                                             .label = Text{.font = "assets/arial.ttf", .message = "Start", .fontSize = 40, .color = Color{255, 255, 255, 255}}});

    const auto options = registry.create();
    registry.addComponent<Transform>(options, Transform{.x = 20, .y = 650, .z = 0});
    registry.addComponent<Button>(options, Button{.shape = Sprite{"assets/orchera/UI/Buttons/Button_Blue_3Slides.png", {2.85, 2}},
                                               .onClick =
                                                   [&]()
                                               {
                                                   // game::RestrictedGame::instance().scenes().load("options");
                                               },
                                               .label = Text{.font = "assets/arial.ttf", .message = "Options", .fontSize = 40, .color = Color{255, 255, 255, 255}}});

    const auto quit = registry.create();
    registry.addComponent<Transform>(quit, Transform{.x = 20, .y = 800, .z = 0});
    registry.addComponent<Button>(quit, Button{.shape = Sprite{"assets/orchera/UI/Buttons/Button_Blue_3Slides.png", {2.85, 2}},
                                            .onClick = [&]() { engine::RestrictedGame::instance().stop(); },
                                            .label = Text{.font = "assets/arial.ttf", .message = "Quit", .fontSize = 40, .color = Color{255, 255, 255, 255}}});
}

void HomeScreen::onEnter(ecs::Registry& registry, const AScene& lastScene) { registry.clear(); }

void HomeScreen::onExit() {}

void HomeScreen::onExit(ecs::Registry& registry, const AScene& nextScene) {}