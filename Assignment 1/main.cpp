#include <SFML/Graphics.hpp>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <list>
#include <memory>
#include <sstream>
#include <vector>

enum shapeTag
{
    Rect,
    Circle
};

struct myFont
{
    sf::Font fontData;
    uint32_t size;
    sf::Color color;
};

struct myShape
{
    sf::Vector2f vel;
    shapeTag type;
    sf::Text label;

    myShape(shapeTag t, const myFont &f) : type(t), label(f.fontData)
    {
        label.setCharacterSize(f.size);
        label.setFillColor(f.color);
        label.setOutlineColor(f.color);
    }
    virtual sf::Shape &getSFMLShape() = 0;
    virtual ~myShape() = default;
};

struct myRect : myShape
{
    sf::RectangleShape rect;
    myRect(sf::Vector2f size, const myFont &f)
        : myShape(shapeTag::Rect, f), rect(size)
    {
    }
    sf::Shape &getSFMLShape() override { return rect; }
};

struct myCircle : myShape
{
    sf::CircleShape circle;
    myCircle(float radius, const myFont &f)
        : myShape(shapeTag::Circle, f), circle(radius)
    {
    }
    sf::Shape &getSFMLShape() override { return circle; }
};

std::list<std::vector<std::string>> readConfig()
{
    std::list<std::vector<std::string>> configs;

    std::string configFilename = "config.txt";
    std::ifstream file(configFilename);
    if (!file.is_open())
    {
        std::cerr << configFilename << " did not open correctly" << std::endl;
        return configs;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::vector<std::string> lineVec;
        std::istringstream linestream(line);
        std::string word;
        while (linestream >> word)
        {
            lineVec.push_back(word);
        }
        if (lineVec.empty())
            continue;
        // for (auto token : lineVec)
        // {
        //     std::cout << token << " ";
        // }
        // std::cout << "\n";
        if (lineVec[0] == "Window")
        {
            configs.push_front(std::move(lineVec));
        }
        else if ((lineVec[0] == "Font") &&
                 !configs.empty()) // breaks if Font is first line, guarranteed
                                   // not to be the case.
        {
            configs.insert(std::next(configs.begin()), std::move(lineVec));
        }
        else
        {
            configs.push_back(std::move(lineVec));
        }
    }
    return configs;
}

std::vector<std::shared_ptr<myShape>>
initShapesVec(std::list<std::vector<std::string>>::iterator &config,
              std::list<std::vector<std::string>> &configs, const myFont &f)
{
    std::vector<std::shared_ptr<myShape>> shapesVec;
    for (; config != configs.end(); ++config)
    {
        std::string shapeType = config->at(0);
        std::string shapeName = config->at(1);
        sf::Vector2f initPos = {std::stof(config->at(2)),
                                std::stof(config->at(3))};
        sf::Vector2f initVel = {std::stof(config->at(4)),
                                std::stof(config->at(5))};
        sf::Color color(std::stoi(config->at(6)), std::stoi(config->at(7)),
                        std::stoi(config->at(8)), 255);
        if (shapeType == "Rectangle")
        {
            sf::Vector2f sizeRect = {std::stof(config->at(9)),
                                     std::stof(config->at(10))};
            auto rect = std::make_shared<myRect>(sizeRect, f);
            rect->getSFMLShape().setPosition(initPos);
            rect->label.setString(shapeName);
            sf::FloatRect labelBounds = rect->label.getLocalBounds();
            rect->label.setOrigin(
                {labelBounds.size.x / 2 + labelBounds.position.x,
                 labelBounds.size.y / 2 + labelBounds.position.y});
            rect->vel = initVel;
            rect->getSFMLShape().setFillColor(color);
            shapesVec.push_back(rect);
        }
        else if (shapeType == "Circle")
        {
            float radius = std::stof(config->at(9));
            auto circle = std::make_shared<myCircle>(radius, f);
            circle->getSFMLShape().setPosition(initPos);
            circle->label.setString(shapeName);
            sf::FloatRect labelBounds = circle->label.getLocalBounds();
            circle->label.setOrigin(
                {labelBounds.size.x / 2 + labelBounds.position.x,
                 labelBounds.size.y / 2 + labelBounds.position.y});
            circle->vel = initVel;
            circle->getSFMLShape().setFillColor(color);
            shapesVec.push_back(circle);
        }
        else
        {
            std::cerr << "Bad arguments: " << shapeType
                      << " is not a Rectangle or a Circle." << "\n";
            exit(-1);
        }
    }
    return shapesVec;
}

void updateShapes(std::vector<std::shared_ptr<myShape>> &shapesVec,
                  sf::RenderWindow &window)
{
    for (const auto &shape : shapesVec)
    {
        // position and wall collision math
        sf::Vector2f oldPos = shape->getSFMLShape().getPosition();
        sf::Vector2f shapeSize = shape->getSFMLShape().getLocalBounds().size;
        sf::Vector2f newPos = oldPos + shape->vel;
        if (!(newPos.x >= 0 &&
              newPos.x <= (window.getSize().x - 1 - shapeSize.x)))
        {
            shape->vel.x *= -1;
        }
        if (!(newPos.y >= 0 &&
              newPos.y <= (window.getSize().y - 1 - shapeSize.y)))
        {
            shape->vel.y *= -1;
        }
        shape->getSFMLShape().move(shape->vel);
        sf::Vector2f updatedPos = shape->getSFMLShape().getPosition();

        // text positioning
        sf::FloatRect labelbounds = shape->label.getLocalBounds();
        shape->label.setPosition(
            {updatedPos.x + shapeSize.x / 2, updatedPos.y + shapeSize.y / 2});
    }
}

void renderShapes(const std::vector<std::shared_ptr<myShape>> &shapesVec,
                  sf::RenderWindow &window)
{
    window.clear();                     // clear to recreate/redraw from scratch
    for (const auto &shape : shapesVec) // draw our shapes
    {
        window.draw(shape->getSFMLShape());
        window.draw(shape->label);
    }
    window.display(); // display the window.
}

int main(int argc, char *argv[])
{
    // read the configs from a file
    std::list<std::vector<std::string>> configs = readConfig();

    // set the window size according to the configs (first element in the list)
    auto config = configs.begin();
    sf::Vector2u windowSize = {std::stoi(config->at(1)),
                               std::stoi(config->at(2))};
    sf::RenderWindow window(sf::VideoMode(windowSize), "SFML works!");
    window.setFramerateLimit(60);

    // set the font according to the configs (second element in the list)
    ++config;
    myFont font;
    if (!font.fontData.openFromFile("./" + config->at(1)))
    {
        std::cerr << "Failed to load font!" << std::endl;
        exit(-1);
    }
    font.size = std::stoi(config->at(2));
    font.color = sf::Color(std::stoi(config->at(3)), std::stoi(config->at(4)),
                           std::stoi(config->at(5)), 255);

    // initialize the list of myShapes
    ++config;
    auto shapesVec = initShapesVec(config, configs, font);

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
            // else if (const auto *keyPressed =
            //              event->getIf<sf::Event::KeyPressed>())
            // {
            //     std::cout << "Key pressed with code = "
            //               << (int)keyPressed->scancode << std::endl;

            //     if (keyPressed->scancode == sf::Keyboard::Scancode::X)
            //     {
            //         // reverse the direction of the circle on the screen
            //         circleMoveSpeed *= -1.0f;
            //     }
            // }
        } // end event loop

        // update positions and handle collisions
        updateShapes(shapesVec, window);

        // render the window
        renderShapes(shapesVec, window);
    }
}