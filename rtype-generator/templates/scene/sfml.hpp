/*
** EPITECH PROJECT, 2024
** rtype
** File description:
** {{NAME}}.hpp
*/

#ifndef{{UPPER_NAME } } _HPP
#define{{UPPER_NAME } } _HPP

#include <ECS/Registry.hpp>
#include <Engine/AScene.hpp>
#include <PremadeModules/Rendering/SFML/SFMLEventAwareScene.hpp>
#include <PremadeModules/Rendering/SFML/SFMLRenderingScene.hpp>
#include <SFML/Window/Keyboard.hpp>

class {
    {
        NAME
    }
} final : public engine::AScene, public SFMLRenderingScene, public SFMLEventAwareScene
{
  public:
    explicit {{NAME}}(const std::string& name) : AScene(name) {}

    void initialize() override;

    void update(ecs::Registry & registry, const double& deltaTime) override;

    void render(ecs::Registry & registry, RenderQueue<SFMLRenderingScene::Request> & requests) override;

    void trigger(const sf::Event& event, ecs::Registry& registry) override;

    void onEnter(ecs::Registry & registry) override;

    void onEnter(ecs::Registry & registry, const AScene& lastScene) override;

    void onExit() override;

    void onExit(ecs::Registry & registry, const AScene& nextScene) override;

  private:
};

#endif // {{UPPER_NAME}}_HPP
