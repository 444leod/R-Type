/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** Game.cpp
*/

#include "Game.hpp"

#include <Engine/RestrictedGame.hpp>
#include <set>

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Button.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"
#include "PremadeComponents/WorldTransform.hpp"

#include "Components/Border.hpp"
#include "Components/DamageProtection.hpp"
#include "Components/Player.hpp"
#include "Components/Weapon.hpp"
#include "Systems/HealthRenderingSystem.hpp"
#include "Systems/PlayerMonsterCollisionSystem.hpp"
#include "Systems/PlayerUpdateSystem.hpp"

void Game::initialize()
{
    this->_updateSystems.push_back(std::make_unique<AnimateSystem>());
}

void Game::loadResources(std::unique_ptr<SFMLRenderingScene::ResourcesManagerType>& resourcesManager)
{
    // resourcesManager->loadFont("assets/arial.ttf", "assets/arial.ttf");
    // resourcesManager->loadTexture("assets/orchera/Factions/Knights/Troops/Archer/Red/Archer_Red.png",
    //                              "assets/orchera/Factions/Knights/Troops/Archer/Red/Archer_Red.png");
    // resourcesManager->loadTexture("assets/orchera/map.png", "assets/orchera/map.png");
}

void Game::update(ecs::Registry& registry, const double& deltaTime)
{
    executeUpdateSystems(registry, deltaTime);
}

void Game::onEnter(ecs::Registry&)
{
    throw std::runtime_error("Game scene should not be entered without a network module");
}

void Game::onEnter(ecs::Registry& registry, const AScene&)
{
    registry.clear<Button>();
    registry.clear<Transform>();
    registry.clear<Sprite>();

    const auto topBorder = registry.create();
    registry.addComponent(topBorder, Transform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(topBorder, WorldTransform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(topBorder, Border{.width = 598, .height = 155});

    const auto bottomBorder = registry.create();
    registry.addComponent(bottomBorder, Transform{.x = 0, .y = 1012 - 50 - 25, .z = 0});
    registry.addComponent(bottomBorder, WorldTransform{.x = 0, .y = 1012 - 50 - 25, .z = 0});
    registry.addComponent(bottomBorder, Border{.width = 598, .height = 50 + 20});

    const auto leftBorder = registry.create();
    registry.addComponent(leftBorder, Transform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(leftBorder, WorldTransform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(leftBorder, Border{.width = 50 + 30, .height = 1012});

    const auto rightBorder = registry.create();
    registry.addComponent(rightBorder, Transform{.x = 598 - 50 - 30, .y = 0, .z = 0});
    registry.addComponent(rightBorder, WorldTransform{.x = 598 - 50 - 30, .y = 0, .z = 0});
    registry.addComponent(rightBorder, Border{.width = 50 + 30, .height = 1012});

    _player = registry.create();
    registry.addComponent(
        _player,
        Sprite(
            "assets/orchera/Factions/Knights/Troops/Archer/Red/Archer_Red.png",
            {1, 1},
            {192 / 2, 192 / 2},
            IntRect{.left = 0, .top = 0, .width = 192, .height = 192}
        )
    );
    registry.addComponent(_player, Transform{.x = 322, .y = 736, .z = 0});
    registry.addComponent(_player, WorldTransform{.x = 322, .y = 736, .z = 0});
    registry.addComponent(
        _player,
        Animation{
            .elapsedTime = 0,
            .frameSize = {192, 192},
            .frameDuration = .20f,
            .frameCount = 6,
            .loop = true,
            .currentFrame = 0,
        }
    );
    registry.addComponent<Velocity>(_player, Velocity{.x = 0, .y = 0});
    registry.addComponent<Hitbox>(
        _player,
        Hitbox{
            .shape = shape::Circle{.radius = 30, .fillColor = {100, 100, 100, 80}},
        }
    );
    registry.addComponent(
        _player,
        shape::Circle{
            .radius = 5,
            .fillColor = {255, 0, 0},
        }
    );

    registry.addComponent(
        _player,
        Weapon{
            .weapon = Bow{
                .shootDelay = 0.1f, .shootCooldown = 0, .attackSpeed = 0.05f, .range = 2000, .pierce = 3, .damage = 10
            }
        }
    );

    registry.addComponent(_player, Health{.health = 100, .maxHealth = 100});
    registry.addComponent(_player, Player{});
    registry.addComponent(_player, Target{.state = Target::State::IDLE});

    this->_updateSystems.push_back(std::make_unique<PlayerUpdateSystem>(_player));
    this->_updateSystems.push_back(std::make_unique<PlayerMonsterCollisionSystem>(_player));

    // registry.addComponent(player, Debug{});

    const auto map = registry.create();
    registry.addComponent(map, Sprite("assets/orchera/map.png", {1.4375, 1.4375}));
    registry.addComponent(map, Transform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(map, WorldTransform{.x = 0, .y = 0, .z = 0});

    //    _playerShotSystem = std::make_unique<PlayerShotSystem>(registry);

    // sceneRenderingModule->systems().push_back(std::make_unique<HealthRenderingSystem>());

    // sceneRenderingModule->addHandler(
    //     [](const sf::Event& event) { return event.is<sf::Event::KeyPressed>() || event.is<sf::Event::KeyReleased>();
    //     }, [this, &registry](const sf::Event& event) {
    //         constexpr float SPEED = 60.0f;
    //         auto& [x, y] = registry.get<Velocity>(_player);

    //         if (event.is<sf::Event::KeyPressed>()) {
    //             _pressedKeys.insert(event.getIf<sf::Event::KeyPressed>()->code);
    //         } else if (event.is<sf::Event::KeyReleased>()) {
    //             _pressedKeys.erase(event.getIf<sf::Event::KeyReleased>()->code);
    //         }

    //         x = 0.0f;
    //         y = 0.0f;

    //         if (_pressedKeys.contains(sf::Keyboard::Key::Up))
    //             y -= 1;
    //         if (_pressedKeys.contains(sf::Keyboard::Key::Down))
    //             y += 1;
    //         if (_pressedKeys.contains(sf::Keyboard::Key::Left))
    //             x -= 1;
    //         if (_pressedKeys.contains(sf::Keyboard::Key::Right))
    //             x += 1;
    //         const float norm = std::sqrt(x * x + y * y);
    //         if (norm == 0)
    //             return;
    //         x *= SPEED / norm;
    //         y *= SPEED / norm;
    //         registry.removeComponent<Animation>(_player);
    //         registry.get<Sprite>(_player).textureRect = {.left = 0, .top = 0, .width = 192, .height = 192};
    //     }
    // );
}

void Game::render(ecs::Registry& registry, RenderQueue<SFMLRenderingScene::Request>& renderQueue)
{
    // executeRenderSystems(registry, renderQueue);
}

void Game::trigger(const sf::Event& event, ecs::Registry& registry)
{
    // Handle events
}

void Game::onExit() {}

void Game::onExit(ecs::Registry&, const AScene& nextScene) {}
