#include <SFML/Graphics.hpp>
#include <iostream>

int main(int argc, char *argv[])
{
    // create a new window of size 400 by 400 pixels
    // top-left of the window is (0,0) and bottom-right is (w,h)
    const int wWidth = 640;
    const int wHeight = 480;
    sf::RenderWindow window(sf::VideoMode({wWidth, wHeight}), "SFML works!");

    // let's make a shape that we will draw to the screen
    sf::CircleShape circle(50); // create a circle shape with radius 50
    circle.setFillColor(sf::Color::Green); // set the circle color to green
    circle.setPosition(
        {300.0f, 300.0f});         // set the top-left position of the circle
    float circleMoveSpeed = 0.01f; // we will use this to move the circle later

    // let's load a font so we can display some text
    sf::Font myFont;

    // attempt to load the font from a file
    if (!myFont.openFromFile("./fonts/PlayfairDisplay-Regular.ttf"))
    {
        std::cerr << "Failed to load font!" << std::endl;
        exit(-1);
    }

    // set up the text object that will be drawn to the screen
    sf::Text text(
        myFont, "Sample Text",
        24); // changed the order, font is first then the text, then the size

    // position the top-left corner of the text so that the text aligns on the
    // bottom text character size is in pixels, so move the text up from the
    // bottom by its height
    text.setPosition({0, wHeight - (float)text.getCharacterSize()});

    while (window.isOpen())
    {
        // event handling (changed from video)
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto *keyPressed =
                         event->getIf<sf::Event::KeyPressed>())
            {
                std::cout << "Key pressed with code = "
                          << (int)keyPressed->scancode << std::endl;

                if (keyPressed->scancode == sf::Keyboard::Scancode::X)
                {
                    // reverse the direction of the circle on the screen
                    circleMoveSpeed *= -1.0f;
                }
            }
        } // end event loop

        // basic animation - move each frame if it's still in frame
        circle.setPosition(circle.getPosition() -
                           sf::Vector2f{circleMoveSpeed, circleMoveSpeed});

        // render the window
        window.clear();      // clear to recreate/redraw from scratch
        window.draw(circle); // draw our two objects
        window.draw(text);
        window.display(); // display the window.
    }
}