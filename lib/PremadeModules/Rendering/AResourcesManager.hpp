/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** ResourcesManager.hpp
*/

#ifndef RESOURCES_MANAGER_HPP
#define RESOURCES_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <string>

template <typename FontType, typename TextureType>
class AResourcesManager {
  public:
    AResourcesManager() = default;
    AResourcesManager(const AResourcesManager&) = delete;
    AResourcesManager& operator=(const AResourcesManager&) = delete;
    AResourcesManager(AResourcesManager&&) = delete;
    AResourcesManager& operator=(AResourcesManager&&) = delete;

    virtual ~AResourcesManager() = default;

    virtual TextureType& getTexture(const std::string& name) = 0;
    virtual void loadTexture(const std::string& name, const std::string& path) = 0;

    virtual FontType& getFont(const std::string& name) = 0;
    virtual void loadFont(const std::string& name, const std::string& path) = 0;
};

#endif // RESOURCES_MANAGER_HPP
