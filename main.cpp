#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <array>
#include <cmath>
#include <iostream>
#include <ctime>

/// Item 4
class MyFont {
public:
    MyFont(const MyFont&) = delete;
    MyFont& operator=(const MyFont&) = delete;
    static const sf::Font& Instance() {
        static MyFont instance;
        return instance.m_font;
    }
protected:
    MyFont() {
        if(!m_font.openFromFile("assets/text.otf"))
            throw std::runtime_error("Failed to load font!\n");
    }
private:
    sf::Font m_font;
};

/// Item 2
void generate_captcha(const sf::View& view, std::array<sf::Text, 5>& captcha) {
    sf::Vector2f view_size = view.getSize();
    sf::Vector2f view_center = view.getCenter();

    float bukva_size_limit = std::min(view_size.x / captcha.size(), view_size.y / captcha.size());

/// generate bukvs
    for(size_t i = 0; i < captcha.size(); ++i) {
        char bukva = static_cast<char>(65 + (rand() % 26));
        captcha[i].setString(bukva);

        unsigned bukva_size_rand = 10 + rand() % static_cast<unsigned>(bukva_size_limit);
        captcha[i].setCharacterSize(bukva_size_rand);

        sf::Color color(rand() % 256, rand() % 256, rand() % 256);
        captcha[i].setFillColor(color);

        sf::Angle degree_rand = sf::degrees(rand() % 61 - 30);
        captcha[i].setRotation(degree_rand);

        sf::FloatRect bounds = captcha[i].getLocalBounds();
        captcha[i].setOrigin({bounds.size.x / 2.0f, bounds.size.y / 2.0f});
    }

/// captcha positioning
    float total_bukvs_width = 0;
    for(size_t i = 0; i < captcha.size(); ++i)
        total_bukvs_width += captcha[i].getLocalBounds().size.x;

    float space = (view_size.x - total_bukvs_width) / (captcha.size() + 1);
    float bound_left = view_center.x - view_size.x / 2.0f;

    float current_x = 0.0f;
    for(size_t i = 0; i < captcha.size(); ++i) {
        float width = captcha[i].getLocalBounds().size.x;
        float center_x = bound_left + (i + 1) * space + current_x + width / 2.0f;
        captcha[i].setPosition({ center_x, view_center.y });
        current_x += width;
    }
}

/// Item 5
bool compare(const sf::Text& user_input, const std::array<sf::Text, 5>& captcha) {
    std::string input = user_input.getString();
    std::string captcha_string;

    for(size_t i = 0; i < captcha.size(); ++i)
        captcha_string.push_back(captcha[i].getString()[0]);

    if(captcha_string.size() != input.size())
        return false;

    for(size_t i = 0; i < captcha.size(); ++i)
        if(input[i] > 96 && input[i] < 123)
            input[i] -= 32;

    return captcha_string == input;
}

/// Item 3, 5, 6
void event_handling(sf::RenderWindow& window, sf::Text& user_input, std::array<sf::Text, 5>& captcha, sf::View& view) {
    while(auto event = window.pollEvent()) {
        /// Item 6
        if(event->is<sf::Event::Closed>()) {
            user_input.setString("");
            generate_captcha(view, captcha);
        }
        /// Item 6
        if(auto ptr_event = event->getIf<sf::Event::Resized>()) {
            view.setSize(sf::Vector2f{ ptr_event->size });
            window.setView(view);
            user_input.setString("");
            user_input.setPosition(sf::Vector2f{  view.getCenter().x - view.getSize().x / 2.0f + 5.0f,
                view.getCenter().y - view.getSize().y / 2.0f + 15.0f});
            generate_captcha(view, captcha);
        }
        /// Item 3
        else if(auto ptr_event = event->getIf<sf::Event::TextEntered>()) {
            std::cout << "Entered character: "
                        << static_cast<char>(ptr_event->unicode) << '\n';
            if((ptr_event->unicode > 64 && ptr_event->unicode < 91) ||
                (ptr_event->unicode > 96 && ptr_event->unicode < 123)) {
                user_input.setString(user_input.getString() + ptr_event->unicode);
            }
        }
        /// Item 5
        else if(auto ptr_event = event->getIf<sf::Event::KeyPressed>()) {
            if(ptr_event->code == sf::Keyboard::Key::Backspace) {
                std::string input = user_input.getString();
                input.pop_back();
                user_input.setString(input);
            }
            if(ptr_event->code == sf::Keyboard::Key::Enter) {
                if(compare(user_input, captcha)) {
                    window.close();
                } else {
                    user_input.setString("");
                    generate_captcha(view, captcha);
                }
            }
            if(ptr_event->code == sf::Keyboard::Key::LControl)
                window.close();
        }
    }
}

void render(sf::RenderWindow& window, const std::array<sf::Text, 5>& captcha, const sf::Text& user_input) {
    window.clear();
    for(const auto& bukva : captcha)
        window.draw(bukva);
    window.draw(user_input);
    window.display();
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::RenderWindow window{ sf::VideoMode({ 400,300 }), "Tired of entering captcha? Then press left CTRL key and captcha will close!" };
    window.setKeyRepeatEnabled(false);

    sf::View view = window.getView();

    /// Item 2
    std::array<sf::Text, 5> captcha{ MyFont::Instance(),
        MyFont::Instance(), MyFont::Instance(),
        MyFont::Instance(),MyFont::Instance()
    };

    /// Item 3
    sf::Text user_input(MyFont::Instance());
    user_input.setFillColor(sf::Color::Red);
    user_input.setPosition({5.0f, 15.0f});

    generate_captcha(view, captcha);
    while(window.isOpen()) {
        event_handling(window, user_input, captcha, view);
        render(window, captcha, user_input);
    }
}