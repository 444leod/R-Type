/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ASceneModule
*/

#ifndef LIB_ENGINE_MODULES_ASCENEMODULE_HPP_
#define LIB_ENGINE_MODULES_ASCENEMODULE_HPP_

namespace engine {
    class AScene;

    class ASceneModule {
      public:
        explicit ASceneModule(AScene& scene) : _scene(scene) {}
        ASceneModule(const ASceneModule&) = delete;
        ASceneModule& operator=(const ASceneModule&) = delete;
        ASceneModule(ASceneModule&&) = delete;
        ASceneModule& operator=(ASceneModule&&) = delete;
        virtual ~ASceneModule() = default;

      protected:
        AScene& _scene;
    };
} // namespace engine

#endif // LIB_ENGINE_MODULES_ASCENEMODULE_HPP_