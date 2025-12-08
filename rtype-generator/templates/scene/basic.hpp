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

class {
    {
        NAME
    }
} final : public engine::AScene
{
  public:
    explicit {{NAME}}(const std::string& name) : AScene(name) {}

    void initialize() override;

    void update(ecs::Registry & registry, const double& deltaTime) override;

    void onEnter(ecs::Registry & registry) override;

    void onEnter(ecs::Registry & registry, const AScene& lastScene) override;

    void onExit() override;

    void onExit(ecs::Registry & registry, const AScene& nextScene) override;

  private:
};

#endif // {{UPPER_NAME}}_HPP
