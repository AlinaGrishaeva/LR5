#include "Cells.h"
#include <string>

using namespace std;

Cells::Cells(bool open, int nearby)
{
    opened = open;
    flagged = false;
    nearbyMines = nearby;
}

Cells::~Cells()
{
}

bool Cells::isOpen() const
{
    return opened;
}

bool Cells::isFlagged() const
{
    return flagged;
}

void Cells::setFlag()
{
    if (!opened)
    {
        flagged = !flagged;
    }
}

void Cells::drawBackground(sf::RenderWindow& window,
                           int x, int y, int size,
                           sf::Texture& texture)
{
    sf::Sprite sprite;
    sprite.setTexture(texture);
    sprite.setPosition(static_cast<float>(x), static_cast<float>(y));
    sprite.setScale(static_cast<float>(size) / 32.0f,
                    static_cast<float>(size) / 32.0f);
    window.draw(sprite);
}

void Cells::drawFlag(sf::RenderWindow& window,
                     int x, int y, int size)
{
    sf::RectangleShape pole(sf::Vector2f(3.0f, size / 2.0f));
    pole.setPosition(static_cast<float>(x) + size / 3.0f,
                     static_cast<float>(y) + size / 4.0f);
    pole.setFillColor(sf::Color::Black);

    sf::ConvexShape flag;
    flag.setPointCount(3);
    flag.setPoint(0, sf::Vector2f(0.0f, 0.0f));
    flag.setPoint(1, sf::Vector2f(size / 3.0f, size / 6.0f));
    flag.setPoint(2, sf::Vector2f(0.0f, size / 3.0f));
    flag.setPosition(static_cast<float>(x) + size / 3.0f + 3.0f,
                     static_cast<float>(y) + size / 4.0f);
    flag.setFillColor(sf::Color::Red);

    window.draw(pole);
    window.draw(flag);
}

void Cells::drawNumber(sf::RenderWindow& window,
                       int x, int y, int size,
                       sf::Font& font)
{
    if (nearbyMines == 0)
    {
        return;
    }

    sf::Color colors[9] =
    {
        sf::Color::Black,
        sf::Color::Blue,
        sf::Color::Green,
        sf::Color::Red,
        sf::Color(0, 0, 128),
        sf::Color(128, 0, 0),
        sf::Color::Cyan,
        sf::Color::Black,
        sf::Color(100, 100, 100)
    };

    sf::Text text;
    text.setFont(font);
    text.setString(to_string(nearbyMines));
    text.setCharacterSize(22);
    text.setStyle(sf::Text::Bold);
    text.setFillColor(colors[nearbyMines]);
    text.setPosition(static_cast<float>(x) + size / 3.0f,
                     static_cast<float>(y) + size / 8.0f);

    window.draw(text);
}

ClosedSafeCell::ClosedSafeCell() : Cells(false, 0)
{
}

bool ClosedSafeCell::isMine() const
{
    return false;
}

Cells* ClosedSafeCell::open(int nearby) const
{
    return new OpenSafeCell(nearby);
}

void ClosedSafeCell::draw(sf::RenderWindow& window,
                          int x, int y, int size,
                          sf::Font& font,
                          sf::Texture& closedTexture,
                          sf::Texture& openTexture)
{
    drawBackground(window, x, y, size, closedTexture);

    if (flagged)
    {
        drawFlag(window, x, y, size);
    }
}

OpenSafeCell::OpenSafeCell(int nearby) : Cells(true, nearby)
{
}

bool OpenSafeCell::isMine() const
{
    return false;
}

Cells* OpenSafeCell::open(int nearby) const
{
    return nullptr;
}

void OpenSafeCell::draw(sf::RenderWindow& window,
                        int x, int y, int size,
                        sf::Font& font,
                        sf::Texture& closedTexture,
                        sf::Texture& openTexture)
{
    drawBackground(window, x, y, size, openTexture);
    drawNumber(window, x, y, size, font);
}

ClosedMineCell::ClosedMineCell() : Cells(false, 0)
{
}

bool ClosedMineCell::isMine() const
{
    return true;
}

Cells* ClosedMineCell::open(int nearby) const
{
    return new OpenMineCell();
}

void ClosedMineCell::draw(sf::RenderWindow& window,
                          int x, int y, int size,
                          sf::Font& font,
                          sf::Texture& closedTexture,
                          sf::Texture& openTexture)
{
    drawBackground(window, x, y, size, closedTexture);

    if (flagged)
    {
        drawFlag(window, x, y, size);
    }
}

OpenMineCell::OpenMineCell() : Cells(true, 0)
{
}

bool OpenMineCell::isMine() const
{
    return true;
}

Cells* OpenMineCell::open(int nearby) const
{
    return nullptr;
}

void OpenMineCell::draw(sf::RenderWindow& window,
                        int x, int y, int size,
                        sf::Font& font,
                        sf::Texture& closedTexture,
                        sf::Texture& openTexture)
{
    drawBackground(window, x, y, size, openTexture);

    sf::CircleShape mine(size / 4.0f);
    mine.setFillColor(sf::Color::Black);
    mine.setPosition(static_cast<float>(x) + size / 4.0f,
                     static_cast<float>(y) + size / 4.0f);
    window.draw(mine);
}
