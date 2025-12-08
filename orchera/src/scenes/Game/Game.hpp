/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** Game.hpp
*/

#ifndef GAME_HPP
#define GAME_HPP

#include <ECS/Registry.hpp>
#include <Engine/AScene.hpp>
#include <chrono>
#include <memory>

// From Game Engine
#include "PremadeSystems/Update/AnimateSystem.hpp"
#include "PremadeSystems/Update/MovementSystem.hpp"

// #include "PremadeSystems/Update/CollisionSystem.hpp"

#include "SharedSystems/RemoveOutOfBoundProjectilesSystem.hpp"

// Game specific
#include <SFML/Window/Keyboard.hpp>
#include <set>

#include "PremadeModules/Rendering/SFML/SFMLEventAwareScene.hpp"
#include "PremadeModules/Rendering/SFML/SFMLRenderingScene.hpp"

#include "Systems/ArrowMonsterCollisionSystem.hpp"
#include "Systems/AttackSystem.hpp"
#include "Systems/BorderCollisionSystem.hpp"
#include "Systems/DamageProtectionSystem.hpp"
#include "Systems/DeathUpdateSystem.hpp"
#include "Systems/MonsterUpdateSystem.hpp"
#include "Systems/PlayerMonsterCollisionSystem.hpp"

class Game final : public engine::AScene, public SFMLRenderingScene, public SFMLEventAwareScene {
  public:
    explicit Game(const std::string& name) : AScene(name)
    {
        this->_updateSystems.push_back(std::make_unique<MovementSystem>());
        this->_updateSystems.push_back(std::make_unique<RemoveOutOfBoundProjectilesSystem>());
        this->_updateSystems.push_back(std::make_unique<AnimateSystem>());
        // this->_updateSystems.push_back(std::make_unique<CollisionSystem>());
        this->_updateSystems.push_back(std::make_unique<AttackSystem>());
        this->_updateSystems.push_back(std::make_unique<MonsterUpdateSystem>());
        this->_updateSystems.push_back(std::make_unique<BorderCollisionSystem>());
        this->_updateSystems.push_back(std::make_unique<DamageProtectionSystem>());
        this->_updateSystems.push_back(std::make_unique<DeathUpdateSystem>());
        this->_updateSystems.push_back(std::make_unique<ArrowMonsterCollisionSystem>());
    }

    void initialize() override;

    void update(ecs::Registry& registry, const double& deltaTime) override;

    void render(ecs::Registry& registry, RenderQueue<SFMLRenderingScene::Request>& renderQueue) override;
    void loadResources(std::unique_ptr<SFMLRenderingScene::ResourcesManagerType>& resourcesManager) override;

    void trigger(const sf::Event& event, ecs::Registry& registry) override;

    void onEnter(ecs::Registry& registry) override;

    void onEnter(ecs::Registry& registry, const AScene& lastScene) override;

    void onExit() override;

    void onExit(ecs::Registry& registry, const AScene& nextScene) override;

  private:
  public:
  private:
    std::set<sf::Keyboard::Key> _pressedKeys;
    ecs::Entity _player = 0;
};

#endif // GAME_HPP
