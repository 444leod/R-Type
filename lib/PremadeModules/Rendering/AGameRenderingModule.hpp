/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** AGameRenderingModule
*/

#ifndef GAME_RENDERING_MODULE_HPP_
#define GAME_RENDERING_MODULE_HPP_

#include <cassert>
#include <string>
#include <utility>

#include "AResourcesManager.hpp"
#include "Engine/AScene.hpp"
#include "Engine/Modules/AGameModule.hpp"
#include "IEventAwareScene.hpp"
#include "IRenderingScene.hpp"
#include "RenderQueue.hpp"
#include "RenderRequest.hpp"

namespace ecs {
    class Registry;
}

template <typename TargetType, typename EventType, typename FontType, typename TextureType>
class AGameRenderingModule : public engine::AGameModule {
    using ResourcesManagerType = AResourcesManager<FontType, TextureType>;
    using Request = RenderRequest<TargetType, FontType, TextureType>;

  public:
    AGameRenderingModule(
        std::string title,
        unsigned int width,
        unsigned int height,
        std::unique_ptr<ResourcesManagerType> resourcesManager
    )
        : _title(std::move(title)), _width(width), _height(height), _resourcesManager(std::move(resourcesManager))
    {}
    ~AGameRenderingModule() override = default;

    // AGameRenderingModule(const AGameRenderingModule&) = delete;
    // AGameRenderingModule& operator=(const AGameRenderingModule&) = delete;
    // AGameRenderingModule(AGameRenderingModule&&) = delete;
    // AGameRenderingModule& operator=(AGameRenderingModule&&) = delete;

    void setTitle(const std::string& newTitle)
    {
        this->_title = newTitle;
        this->onTitleChange(newTitle);
    }

    void setSize(const unsigned int& width, const unsigned int& height)
    {
        this->_width = width;
        this->_height = height;
        this->onResize(width, height);
    }

    void update(ecs::Registry& registry) override
    {
        while (auto event = this->pollEvents()) {
            if (this->isWindowClosedEvent(*event)) {
                engine::RestrictedGame::Instance().stop();
                return;
            }
            this->_cachedEventAware->trigger(*event, registry);
        }
        this->beginFrame();

        _requestBuffer.clear();
        RenderQueue<Request> requestQueue(_requestBuffer);
        _cachedRenderable->render(registry, requestQueue);

        std::sort(_requestBuffer.begin(), _requestBuffer.end(), [](const Request& a, const Request& b) {
            return a.sortKey < b.sortKey;
        });

        TargetType& target = this->target();
        for (const auto& req : _requestBuffer) {
            req.renderFn(req.data, target, req.worldTransform, *_resourcesManager);
        }

        this->endFrame();
    }

    void refresh(engine::AScene& scene) override
    {
        this->_cachedRenderable = dynamic_cast<IRenderingScene<TargetType, FontType, TextureType>*>(&scene);
        if (this->_cachedRenderable == nullptr) {
            throw std::runtime_error(
                "Scene " + scene.name()
                + " is not renderable, it must inherit from the correct templated IRenderingScene"
            );
        }

        this->_cachedRenderable->loadResources(this->_resourcesManager);

        this->_cachedEventAware = dynamic_cast<IEventAwareScene<EventType>*>(&scene);
        if (this->_cachedEventAware == nullptr) {
            throw std::runtime_error(
                "Scene " + scene.name()
                + " is not event aware, it must inherit from the correct templated IEventAwareScene"
            );
        }
    }

    std::string title() const
    {
        return this->_title;
    }

    unsigned int width() const
    {
        return this->_width;
    }

    unsigned int height() const
    {
        return this->_height;
    }

  protected:
    virtual std::optional<EventType> pollEvents() = 0;
    virtual bool isWindowClosedEvent(const EventType&) const = 0;

    virtual void onTitleChange(const std::string& newTitle) = 0;
    virtual void onResize(const unsigned int& width, const unsigned int& height) = 0;

    virtual void beginFrame() = 0;
    virtual void endFrame() = 0;

    virtual TargetType& target() = 0;

  private:
    std::string _title;
    unsigned int _width;
    unsigned int _height;

    std::vector<Request> _requestBuffer;

    IRenderingScene<TargetType, FontType, TextureType>* _cachedRenderable = nullptr;
    IEventAwareScene<EventType>* _cachedEventAware = nullptr;

    std::unique_ptr<ResourcesManagerType> _resourcesManager;
};

#endif /* !GAME_RENDERING_MODULE_HPP_ */