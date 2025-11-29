/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ASceneRenderingModule
*/

#ifndef LIB_PREMADE_MODULES_RENDERING_ASCENERENDERINGMODULE_HPP_
#define LIB_PREMADE_MODULES_RENDERING_ASCENERENDERINGMODULE_HPP_

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <functional>
#include <memory>
#include <vector>

#include "PremadeSystems/Abstracts/ARenderSystem.hpp"

#include "Engine/Modules/ASceneModule.hpp"

class ASceneRenderingModule final : public engine::ASceneModule {
  public:
    struct PredicateHandler {
        std::function<bool(const sf::Event&)> predicate;
        std::function<void(sf::Event&)> handler;
    };

  public:
    explicit ASceneRenderingModule(engine::AScene& scene) : ASceneModule(scene) {}
    ~ASceneRenderingModule() override = default;

    ASceneRenderingModule(const ASceneRenderingModule&) = delete;
    ASceneRenderingModule& operator=(const ASceneRenderingModule&) = delete;
    ASceneRenderingModule(ASceneRenderingModule&&) = delete;
    ASceneRenderingModule& operator=(ASceneRenderingModule&&) = delete;

    void executeSystems(ecs::Registry& registry, sf::RenderWindow& window) const noexcept
    {
        for (const auto& system : this->_systems)
            system->execute(registry, window);
    }

    void trigger(sf::Event& event)
    {
        for (const auto& [predicate, handler] : this->_handlers)
            if (predicate(event))
                handler(event);
    }

    void addHandler(
        const std::function<bool(const sf::Event&)>& predicate, const std::function<void(sf::Event&)>& handler
    )
    {
        this->_handlers.push_back(PredicateHandler{.predicate = predicate, .handler = handler});
    }

    std::vector<std::unique_ptr<ARenderSystem>>& systems() noexcept
    {
        return this->_systems;
    }

  private:
    std::vector<PredicateHandler> _handlers;
    std::vector<std::unique_ptr<ARenderSystem>> _systems;
};

#endif // LIB_PREMADE_MODULES_RENDERING_ASCENERENDERINGMODULE_HPP_