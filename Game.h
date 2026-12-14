#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "Cells.h"

using namespace std;

class Game
{
private:
    static const int MAX_SIZE = 16;
    static const int CELL_SIZE = 30;

    
    Cells* field[MAX_SIZE][MAX_SIZE];

    int rows;
    int cols;
    int totalMines;
    int foundMines;
    int gameState;
    int difficulty;

    bool generated;

    int boardX;
    int boardY;

    sf::RenderWindow window;
    sf::Font font;
    sf::Texture closedTexture;
    sf::Texture openTexture;

    void createTextures();
    void clearBoard();
    void startGame(int level);
    void generateBoard(int firstRow, int firstCol);
    int countAround(int row, int col);

    void openCell(int row, int col);
    void openEmptyArea(int row, int col);

    void updateFoundMines();
    void checkWin();
    void finishGame();

    void drawMenu();
    void drawGame();
    void handleMouse(sf::Event& event);

public:
    Game();
    ~Game();

    void run();
};

#endif
