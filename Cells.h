#ifndef CELLS_H
#define CELLS_H

#include <SFML/Graphics.hpp>

using namespace std;


class Cells
{
protected:
    bool opened;
    bool flagged;
    int nearbyMines;

    void drawBackground(sf::RenderWindow& window,
                        int x, int y, int size,
                        sf::Texture& texture);

    void drawFlag(sf::RenderWindow& window,
                  int x, int y, int size);

    void drawNumber(sf::RenderWindow& window,
                    int x, int y, int size,
                    sf::Font& font);

public:
    Cells(bool open, int nearby);
    virtual ~Cells();

    virtual bool isMine() const = 0;
    virtual Cells* open(int nearby) const = 0;

    virtual void draw(sf::RenderWindow& window,
                      int x, int y, int size,
                      sf::Font& font,
                      sf::Texture& closedTexture,
                      sf::Texture& openTexture) = 0;

    bool isOpen() const;
    bool isFlagged() const;
    void setFlag();
};


class ClosedSafeCell : public Cells
{
public:
    ClosedSafeCell();
    bool isMine() const override;
    Cells* open(int nearby) const override;

    void draw(sf::RenderWindow& window,
              int x, int y, int size,
              sf::Font& font,
              sf::Texture& closedTexture,
              sf::Texture& openTexture) override;
};


class OpenSafeCell : public Cells
{
public:
    OpenSafeCell(int nearby);
    bool isMine() const override;
    Cells* open(int nearby) const override;

    void draw(sf::RenderWindow& window,
              int x, int y, int size,
              sf::Font& font,
              sf::Texture& closedTexture,
              sf::Texture& openTexture) override;
};


class ClosedMineCell : public Cells
{
public:
    ClosedMineCell();
    bool isMine() const override;
    Cells* open(int nearby) const override;

    void draw(sf::RenderWindow& window,
              int x, int y, int size,
              sf::Font& font,
              sf::Texture& closedTexture,
              sf::Texture& openTexture) override;
};


class OpenMineCell : public Cells
{
public:
    OpenMineCell();
    bool isMine() const override;
    Cells* open(int nearby) const override;

    void draw(sf::RenderWindow& window,
              int x, int y, int size,
              sf::Font& font,
              sf::Texture& closedTexture,
              sf::Texture& openTexture) override;
};

#endif
