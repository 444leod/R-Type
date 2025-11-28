//
// Created by nicolas on 2/8/25.
//

#ifndef INPUTTYPESYSTEM_HPP
#define INPUTTYPESYSTEM_HPP

#include "PremadeComponents/Displayable/Input.hpp"
#include "PremadeSystems/Abstracts/AEventSystem.hpp"

#include <SFML/Graphics.hpp>

inline std::string keyCodeToString(const sf::Keyboard::Key key)
{
    switch (key)
    {
    case sf::Keyboard::Key::A:
        return "A";
    case sf::Keyboard::Key::B:
        return "B";
    case sf::Keyboard::Key::C:
        return "C";
    case sf::Keyboard::Key::D:
        return "D";
    case sf::Keyboard::Key::E:
        return "E";
    case sf::Keyboard::Key::F:
        return "F";
    case sf::Keyboard::Key::G:
        return "G";
    case sf::Keyboard::Key::H:
        return "H";
    case sf::Keyboard::Key::I:
        return "I";
    case sf::Keyboard::Key::J:
        return "J";
    case sf::Keyboard::Key::K:
        return "K";
    case sf::Keyboard::Key::L:
        return "L";
    case sf::Keyboard::Key::M:
        return "M";
    case sf::Keyboard::Key::N:
        return "N";
    case sf::Keyboard::Key::O:
        return "O";
    case sf::Keyboard::Key::P:
        return "P";
    case sf::Keyboard::Key::Q:
        return "Q";
    case sf::Keyboard::Key::R:
        return "R";
    case sf::Keyboard::Key::S:
        return "S";
    case sf::Keyboard::Key::T:
        return "T";
    case sf::Keyboard::Key::U:
        return "U";
    case sf::Keyboard::Key::V:
        return "V";
    case sf::Keyboard::Key::W:
        return "W";
    case sf::Keyboard::Key::X:
        return "X";
    case sf::Keyboard::Key::Y:
        return "Y";
    case sf::Keyboard::Key::Z:
        return "Z";
    case sf::Keyboard::Key::Numpad0:
    case sf::Keyboard::Key::Num0:
        return "0";
    case sf::Keyboard::Key::Numpad1:
    case sf::Keyboard::Key::Num1:
        return "1";
    case sf::Keyboard::Key::Numpad2:
    case sf::Keyboard::Key::Num2:
        return "2";
    case sf::Keyboard::Key::Numpad3:
    case sf::Keyboard::Key::Num3:
        return "3";
    case sf::Keyboard::Key::Numpad4:
    case sf::Keyboard::Key::Num4:
        return "4";
    case sf::Keyboard::Key::Numpad5:
    case sf::Keyboard::Key::Num5:
        return "5";
    case sf::Keyboard::Key::Numpad6:
    case sf::Keyboard::Key::Num6:
        return "6";
    case sf::Keyboard::Key::Numpad7:
    case sf::Keyboard::Key::Num7:
        return "7";
    case sf::Keyboard::Key::Numpad8:
    case sf::Keyboard::Key::Num8:
        return "8";
    case sf::Keyboard::Key::Numpad9:
    case sf::Keyboard::Key::Num9:
        return "9";
    case sf::Keyboard::Key::Space:
        return " ";
    case sf::Keyboard::Key::Comma:
    case sf::Keyboard::Key::Period:
        return ".";
    default:
        return "";
    }
}

class InputTypeSystem final : public AEventSystem
{
  public:
    explicit InputTypeSystem() : AEventSystem("InputTypeSystem") {}

    void execute(ecs::Registry& registry, sf::Event& event) override
    {
        registry.view<Input>().each(
            [&](Input& input)
            {
                if (!input.active)
                    return;

                const auto& keyEvent = event.getIf<sf::Event::KeyPressed>();

                if (keyEvent->code == sf::Keyboard::Key::Backspace && !input.value.empty())
                    input.value.pop_back();
                else if (keyEvent->code == sf::Keyboard::Key::Enter)
                    input.active = false;
                else if (keyEvent->code == sf::Keyboard::Key::Escape)
                {
                    input.active = false;
                    input.value.clear();
                }
                else if (input.value.length() == input.maxLength)
                    return;
                else
                    input.value += keyCodeToString(keyEvent->code);
            });
    }
};

#endif // INPUTTYPESYSTEM_HPP
