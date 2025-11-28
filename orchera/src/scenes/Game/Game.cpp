/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** Game.cpp
*/

#include "Game.hpp"

#include <Engine/RestrictedGame.hpp>

#include "Systems/HealthRenderingSystem.hpp"
#include "Systems/PlayerUpdateSystem.hpp"

#include "../../Components/Border.hpp"
#include "../../Components/DamageProtection.hpp"
#include "../../Components/Player.hpp"
#include "../../Components/Weapon.hpp"

#include "PremadeComponents/Displayable/Animation.hpp"
#include "PremadeComponents/Displayable/Button.hpp"
#include "PremadeComponents/Displayable/Sprite.hpp"

#include "PremadeModules/Rendering/ASceneRenderingModule.hpp"

#include "Config.hpp"
#include <set>

void Game::initialize() { this->_updateSystems.push_back(std::make_unique<AnimateSystem>()); }

void Game::update(ecs::Registry& registry, const double& deltaTime) { _executeUpdateSystems(registry, deltaTime); }

void Game::onEnter(ecs::Registry& registry) { throw std::runtime_error("Game scene should not be entered without a network module"); }

void Game::onEnter(ecs::Registry& registry, const AScene& lastScene)
{
    registry.clear<Button>();
    registry.clear<Transform>();
    registry.clear<Sprite>();

    const auto topBorder = registry.create();
    registry.addComponent(topBorder, Transform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(topBorder, Border{.width = 598, .height = 155});

    const auto bottomBorder = registry.create();
    registry.addComponent(bottomBorder, Transform{.x = 0, .y = 1012 - 50 - 25, .z = 0});
    registry.addComponent(bottomBorder, Border{.width = 598, .height = 50 + 20});

    const auto leftBorder = registry.create();
    registry.addComponent(leftBorder, Transform{.x = 0, .y = 0, .z = 0});
    registry.addComponent(leftBorder, Border{.width = 50 + 30, .height = 1012});

    const auto rightBorder = registry.create();
    registry.addComponent(rightBorder, Transform{.x = 598 - 50 - 30, .y = 0, .z = 0});
    registry.addComponent(rightBorder, Border{.width = 50 + 30, .height = 1012});

    player = registry.create();
    registry.addComponent(player, Sprite("assets/orchera/Factions/Knights/Troops/Archer/Red/Archer_Red.png", {1, 1}, {192 / 2, 192 / 2}, IntRect{0, 0, 192, 192}));
    registry.addComponent(player, Transform{.x = 322, .y = 736, .z = 0});
    registry.addComponent(player, Animation{.elapsedTime = 0, .frameSize = {192, 192}, .frameDuration = .20f, .frameCount = 6, .loop = true, .currentFrame = 0, .onEnd = [](ecs::Entity) {}});
    registry.addComponent<Velocity>(player, Velocity{.x = 0, .y = 0});
    registry.addComponent<Hitbox>(player, Hitbox{.shape = shape::Circle{.radius = 30, .fillColor = {100, 100, 100, 80}},
                                              .onCollision = [this, &registry](const ecs::Entity entity)
                                              {
                                                  if (registry.has_any_of<Monster>(entity) && !registry.has_any_of<DamageProtection>(entity))
                                                  {
                                                      registry.get<Health>(player).health -= 10;
                                                      registry.addComponent(entity, DamageProtection{.duration = 0.3f});
                                                  }
                                              }});
    registry.addComponent(player, shape::Circle{
                                      .radius = 5,
                                      .fillColor = {255, 0, 0},
                                  });

    registry.addComponent(player, Weapon{.weapon = Bow{.shootDelay = 0.5f, .shootCooldown = 0, .attackSpeed = 0.6f, .range = 2000, .pierce = 3, .damage = 10}});

    registry.addComponent(player, Health{.health = 100, .maxHealth = 100});
    registry.addComponent(player, Player{});

    this->_updateSystems.push_back(std::make_unique<PlayerUpdateSystem>(player));

    // registry.addComponent(player, Debug{});

    const auto map = registry.create();
    registry.addComponent(map, Sprite("assets/orchera/map.png", {1.4375, 1.4375}));
    registry.addComponent(map, Transform{.x = 0, .y = 0, .z = -1});

    const auto sceneRenderingModule = this->getModule<ASceneRenderingModule>();
    if (!sceneRenderingModule)
    {
        engine::RestrictedGame::instance().stop();
        std::cerr << "No events module found, exiting..." << std::endl;
    }

    //    _playerShotSystem = std::make_unique<PlayerShotSystem>(registry);

    sceneRenderingModule->systems().push_back(std::make_unique<HealthRenderingSystem>());

    sceneRenderingModule->addHandler([](const sf::Event& event) { return event.is<sf::Event::KeyPressed>() || event.is<sf::Event::KeyReleased>(); },
        [this, &registry](const sf::Event& event)
        {
            constexpr float speed = 60.0f;
            auto& [x, y] = registry.get<Velocity>(player);

            if (event.is<sf::Event::KeyPressed>())
            {
                _pressedKeys.insert(event.getIf<sf::Event::KeyPressed>()->code);
            }
            else if (event.is<sf::Event::KeyReleased>())
            {
                _pressedKeys.erase(event.getIf<sf::Event::KeyReleased>()->code);
            }

            x = 0.0f;
            y = 0.0f;

            if (_pressedKeys.contains(sf::Keyboard::Key::Up))
                y -= 1;
            if (_pressedKeys.contains(sf::Keyboard::Key::Down))
                y += 1;
            if (_pressedKeys.contains(sf::Keyboard::Key::Left))
                x -= 1;
            if (_pressedKeys.contains(sf::Keyboard::Key::Right))
                x += 1;
            const float norm = std::sqrt(x * x + y * y);
            if (norm == 0)
                return;
            x *= speed / norm;
            y *= speed / norm;
            registry.removeComponent<Animation>(player);
            registry.get<Sprite>(player).textureRect = {0, 0, 192, 192};
        });
}

void Game::onExit() {}

void Game::onExit(ecs::Registry&, const AScene& nextScene) {}
