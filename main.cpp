#include <SFML/Graphics.hpp>
#include <array>

void generate_captcha(const sf::View& view) {
    const float alignment_left = 0;
    const float alignment_top = 0;
    const float distance_between = 0;

}

void event_handling(sf::RenderWindow& window) {
    while(auto event = window.pollEvent()) {
        if(event->is<sf::Event::Closed>())
            window.close();

    }
}

void update(sf::RenderWindow& window) {

}

void render(sf::RenderWindow& window) {

}

int main() {

    sf::RenderWindow window{ sf::VideoMode({ 400,300 }), "YOU WON'T PASS!" };

    sf::Font font;
    if(!font.openFromFile("assets/UpsideDownRegular.ttf"))
        throw std::runtime_error("Failed to load font!");

    sf::Text user_input(font, "Ilya");
    /// std::array<sf::Text, 5> captcha;

    while(window.isOpen()) {
        event_handling(window);
        update(window);
        render(window);
    }
}