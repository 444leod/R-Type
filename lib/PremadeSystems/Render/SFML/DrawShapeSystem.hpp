// /*
// ** EPITECH PROJECT, 2024
// ** R-Type
// ** File description:
// ** DrawShapeSystem
// */

// #ifndef DRAW_SHAPE_SYSTEM_HPP_
// #define DRAW_SHAPE_SYSTEM_HPP_

// #include <SFML/Graphics.hpp>

// #include "PremadeSystems/Render/SFML/SFMLRenderSystem.hpp"

// #include "PremadeComponents/Shapes/Circle.hpp"
// #include "PremadeComponents/Shapes/Rectangle.hpp"
// #include "PremadeComponents/Transform.hpp"

// class DrawShapeSystem final : public SFMLRenderSystem {
//   public:
//     DrawShapeSystem() : SFMLRenderSystem("DrawShapeSystem") {}

//     void execute(ecs::Registry& registry, sf::RenderWindow& window, AResourcesManager<sf::Font, sf::Texture>&)
//     override
//     {

//         auto view = registry.view<shape::Circle, Transform>();

//         registry.view<shape::Rectangle, Transform>().each(
//             [&](const ecs::Entity&, const shape::Rectangle& rect, const Transform& transform) {
//                 const auto& [width, height, fillColor, outlineColor, outlineThickness] = rect;
//                 sf::RectangleShape shape(sf::Vector2f(width, height));
//                 shape.setPosition(sf::Vector2f(transform.x + width / 2, transform.y + height / 2));
//                 shape.setFillColor(sf::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
//                 shape.setOutlineColor(sf::Color(outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a));
//                 shape.setOutlineThickness(outlineThickness);
//                 shape.setRotation(sf::degrees(transform.rotation));
//                 shape.setOrigin(sf::Vector2f(width / 2, height / 2));
//                 window.draw(shape);
//             }
//         );

//         registry.view<shape::Circle, Transform>().each(
//             [&](const ecs::Entity&, const shape::Circle& circle, const Transform& transform) {
//                 const auto& [radius, fillColor, outlineColor, outlineThickness] = circle;
//                 sf::CircleShape shape(radius);
//                 shape.setPosition(sf::Vector2f(transform.x, transform.y));
//                 shape.setFillColor(sf::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
//                 shape.setOutlineColor(sf::Color(outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a));
//                 shape.setOutlineThickness(outlineThickness);
//                 shape.setOrigin(sf::Vector2f(radius / 2, radius / 2));
//                 window.draw(shape);
//             }
//         );
//     }

//   private:
//     ecs::SparseSet<sf::Texture> _textures;
// };

// #endif /* !DRAW_SHAPE_SYSTEM_HPP_ */
