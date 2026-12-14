#include "Game.h"

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;


static sf::String makeSfString(const string& value)
{
    return sf::String::fromUtf8(value.begin(), value.end());
}

Game::Game()
{
    rows = 9;
    cols = 9;
    totalMines = 10;
    foundMines = 0;

    generated = false;
    gameState = 0; 
    difficulty = 1;

    boardX = 0;
    boardY = 0;

    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            field[i][j] = nullptr;
        }
    }

    window.create(sf::VideoMode(760, 760), makeSfString("Сапёр"));
    window.setFramerateLimit(60);

    if (!font.loadFromFile("/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf"))
    {
        cout << "Не удалось загрузить шрифт Noto Sans. Проверьте путь к файлу шрифта." << endl;
    }

    createTextures();
    srand(static_cast<unsigned int>(time(0)));
}

Game::~Game()
{
    clearBoard();
}

void Game::createTextures()
{
    
    sf::Image image;

    image.create(32, 32, sf::Color(120, 120, 120));

    for (int i = 0; i < 32; i++)
    {
        image.setPixel(i, 0, sf::Color::White);
        image.setPixel(0, i, sf::Color::White);
        image.setPixel(i, 31, sf::Color::Black);
        image.setPixel(31, i, sf::Color::Black);
    }

    closedTexture.loadFromImage(image);

    image.create(32, 32, sf::Color(190, 190, 190));

    for (int i = 0; i < 32; i++)
    {
        image.setPixel(i, 0, sf::Color(100, 100, 100));
        image.setPixel(0, i, sf::Color(100, 100, 100));
        image.setPixel(i, 31, sf::Color(230, 230, 230));
        image.setPixel(31, i, sf::Color(230, 230, 230));
    }

    openTexture.loadFromImage(image);
}

void Game::clearBoard()
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            delete field[i][j];
            field[i][j] = nullptr;
        }
    }
}

void Game::startGame(int level)
{
    clearBoard();

    difficulty = level;

    if (level == 1)
    {
        rows = 9;
        cols = 9;
        totalMines = 10;
    }
    else if (level == 2)
    {
        rows = 12;
        cols = 12;
        totalMines = 25;
    }
    else
    {
        rows = 16;
        cols = 16;
        totalMines = 40;
    }

    foundMines = 0;
    generated = false;
    gameState = 1;

    
    boardX = (760 - cols * CELL_SIZE) / 2;
    boardY = (590 - rows * CELL_SIZE) / 2;
}

void Game::generateBoard(int firstRow, int firstCol)
{
    bool mineMap[MAX_SIZE][MAX_SIZE] = {};
    int placedMines = 0;

    
    while (placedMines < totalMines)
    {
        int row = rand() % rows;
        int col = rand() % cols;

        if (row == firstRow && col == firstCol)
        {
            continue;
        }

        if (!mineMap[row][col])
        {
            mineMap[row][col] = true;
            placedMines++;
        }
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (mineMap[i][j])
            {
                field[i][j] = new ClosedMineCell();
            }
            else
            {
                field[i][j] = new ClosedSafeCell();
            }
        }
    }

    generated = true;
}

int Game::countAround(int row, int col)
{
    int count = 0;

    for (int i = row - 1; i <= row + 1; i++)
    {
        for (int j = col - 1; j <= col + 1; j++)
        {
            if (i >= 0 && i < rows && j >= 0 && j < cols)
            {
                if (field[i][j] != nullptr && field[i][j]->isMine())
                {
                    count++;
                }
            }
        }
    }

    return count;
}

void Game::openCell(int row, int col)
{
    if (row < 0 || row >= rows || col < 0 || col >= cols)
    {
        return;
    }

    
    if (!generated)
    {
        generateBoard(row, col);
    }

    if (field[row][col] == nullptr)
    {
        return;
    }

    if (field[row][col]->isOpen() || field[row][col]->isFlagged())
    {
        return;
    }

    if (field[row][col]->isMine())
    {
        Cells* newState = field[row][col]->open(0);
        if (newState != nullptr)
        {
            delete field[row][col];
            field[row][col] = newState;
        }
        finishGame();
        gameState = 3;
        return;
    }

    int nearby = countAround(row, col);
    Cells* newState = field[row][col]->open(nearby);

    if (newState != nullptr)
    {
        delete field[row][col];
        field[row][col] = newState;
    }

    if (nearby == 0)
    {
        openEmptyArea(row, col);
    }

    checkWin();
}

void Game::openEmptyArea(int row, int col)
{
    for (int i = row - 1; i <= row + 1; i++)
    {
        for (int j = col - 1; j <= col + 1; j++)
        {
            if (i >= 0 && i < rows && j >= 0 && j < cols)
            {
                if (field[i][j] != nullptr &&
                    !field[i][j]->isOpen() &&
                    !field[i][j]->isFlagged() &&
                    !field[i][j]->isMine())
                {
                    int nearby = countAround(i, j);
                    Cells* newState = field[i][j]->open(nearby);

                    if (newState != nullptr)
                    {
                        delete field[i][j];
                        field[i][j] = newState;
                    }

                    if (nearby == 0)
                    {
                        openEmptyArea(i, j);
                    }
                }
            }
        }
    }
}

void Game::updateFoundMines()
{
    foundMines = 0;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (field[i][j] != nullptr &&
                field[i][j]->isMine() &&
                field[i][j]->isFlagged())
            {
                foundMines++;
            }
        }
    }
}

void Game::checkWin()
{
    int openedSafe = 0;
    int flaggedMines = 0;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (!field[i][j]->isMine() && field[i][j]->isOpen())
            {
                openedSafe++;
            }

            if (field[i][j]->isMine() && field[i][j]->isFlagged())
            {
                flaggedMines++;
            }
        }
    }

    int safeCells = rows * cols - totalMines;

    updateFoundMines();

    if (openedSafe == safeCells || flaggedMines == totalMines)
    {
        gameState = 2;
    }
}

void Game::finishGame()
{
    updateFoundMines();

    
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (field[i][j] != nullptr && field[i][j]->isMine() &&
                !field[i][j]->isOpen())
            {
                delete field[i][j];
                field[i][j] = new OpenMineCell();
            }
        }
    }
}

void Game::handleMouse(sf::Event& event)
{
    int mouseX = event.mouseButton.x;
    int mouseY = event.mouseButton.y;

    
    if (event.mouseButton.button == sf::Mouse::Left && mouseY >= 700 && mouseY <= 750)
    {
        if (mouseX >= 100 && mouseX <= 330)
        {
            clearBoard();
            gameState = 0;
            return;
        }
        if (mouseX >= 430 && mouseX <= 660)
        {
            window.close();
            return;
        }
    }

    if (gameState != 1)
    {
        return;
    }

    if (mouseX < boardX || mouseY < boardY)
    {
        return;
    }

    int col = (mouseX - boardX) / CELL_SIZE;
    int row = (mouseY - boardY) / CELL_SIZE;

    if (row < 0 || row >= rows || col < 0 || col >= cols)
    {
        return;
    }

    if (event.mouseButton.button == sf::Mouse::Left)
    {
        openCell(row, col);
    }
    else if (event.mouseButton.button == sf::Mouse::Right)
    {
        
        if (generated && field[row][col] != nullptr &&
            !field[row][col]->isOpen())
        {
            field[row][col]->setFlag();
            updateFoundMines();
            checkWin();
        }
    }
}

void Game::drawMenu()
{
    sf::Text title;
    title.setFont(font);
    title.setString(makeSfString("САПЁР"));
    title.setCharacterSize(42);
    title.setFillColor(sf::Color::White);
    title.setPosition(300.0f, 145.0f);

    sf::Text subtitle;
    subtitle.setFont(font);
    subtitle.setCharacterSize(22);
    subtitle.setFillColor(sf::Color::White);
    subtitle.setString(makeSfString("Выберите сложность:"));
    subtitle.setPosition(260.0f, 245.0f);

    window.draw(title);
    window.draw(subtitle);

    const char* labels[3] = {
        "Лёгкий (9 x 9, 10 мин)",
        "Средний (12 x 12, 25 мин)",
        "Сложный (16 x 16, 40 мин)"
    };

    for (int i = 0; i < 3; i++)
    {
        sf::RectangleShape button(sf::Vector2f(340.0f, 58.0f));
        button.setPosition(210.0f, 310.0f + i * 78.0f);
        button.setFillColor(sf::Color(75, 105, 145));
        button.setOutlineColor(sf::Color::White);
        button.setOutlineThickness(1.0f);
        window.draw(button);

        sf::Text buttonText;
        buttonText.setFont(font);
        buttonText.setCharacterSize(20);
        buttonText.setFillColor(sf::Color::White);
        buttonText.setString(makeSfString(labels[i]));
        buttonText.setPosition(235.0f, 326.0f + i * 78.0f);
        window.draw(buttonText);
    }

    sf::RectangleShape exitButton(sf::Vector2f(220.0f, 48.0f));
    exitButton.setPosition(270.0f, 560.0f);
    exitButton.setFillColor(sf::Color(145, 75, 75));
    exitButton.setOutlineColor(sf::Color::White);
    exitButton.setOutlineThickness(1.0f);
    window.draw(exitButton);

    sf::Text exitText;
    exitText.setFont(font);
    exitText.setCharacterSize(18);
    exitText.setFillColor(sf::Color::White);
    exitText.setString(makeSfString("Выйти из игры"));
    exitText.setPosition(310.0f, 572.0f);
    window.draw(exitText);

    sf::Text hint;
    hint.setFont(font);
    hint.setCharacterSize(15);
    hint.setFillColor(sf::Color(210, 210, 210));
    hint.setString(makeSfString("Также можно выбрать уровень клавишами 1, 2 или 3"));
    hint.setPosition(155.0f, 650.0f);
    window.draw(hint);
}

void Game::drawGame()
{
    
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (field[i][j] != nullptr)
            {
                field[i][j]->draw(
                    window,
                    boardX + j * CELL_SIZE,
                    boardY + i * CELL_SIZE,
                    CELL_SIZE,
                    font,
                    closedTexture,
                    openTexture
                );
            }
        }
    }

    
    sf::Text info;
    info.setFont(font);
    info.setCharacterSize(18);
    info.setFillColor(sf::Color::White);
    info.setString(makeSfString(
        "Всего мин: " + to_string(totalMines) +
        "       Найдено мин: " + to_string(foundMines)
    ));
    info.setPosition(30.0f, 615.0f);
    window.draw(info);

    sf::Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(15);
    instructions.setFillColor(sf::Color(210, 210, 210));

    if (gameState == 1)
    {
        instructions.setString(makeSfString(
            "ЛКМ - открыть клетку     ПКМ - поставить флаг     R - начать заново"
        ));
        instructions.setPosition(30.0f, 650.0f);
        window.draw(instructions);
    }
    else
    {
        sf::Text result;
        result.setFont(font);
        result.setCharacterSize(22);

        if (gameState == 2)
        {
            result.setString(makeSfString("Вы победили!"));
            result.setFillColor(sf::Color::Green);
        }
        else
        {
            result.setString(makeSfString("Игра окончена!"));
            result.setFillColor(sf::Color::Red);
        }

        result.setPosition(30.0f, 650.0f);
        window.draw(result);

        instructions.setString(makeSfString("Нажмите R, чтобы начать заново"));
        instructions.setPosition(260.0f, 655.0f);
        window.draw(instructions);
    }

    
    sf::RectangleShape menuButton(sf::Vector2f(230.0f, 44.0f));
    menuButton.setPosition(100.0f, 700.0f);
    menuButton.setFillColor(sf::Color(75, 105, 145));
    menuButton.setOutlineColor(sf::Color::White);
    menuButton.setOutlineThickness(1.0f);
    window.draw(menuButton);

    sf::Text menuText;
    menuText.setFont(font);
    menuText.setCharacterSize(17);
    menuText.setFillColor(sf::Color::White);
    menuText.setString(makeSfString("Выбор сложности"));
    menuText.setPosition(125.0f, 710.0f);
    window.draw(menuText);

    sf::RectangleShape exitButton(sf::Vector2f(230.0f, 44.0f));
    exitButton.setPosition(430.0f, 700.0f);
    exitButton.setFillColor(sf::Color(145, 75, 75));
    exitButton.setOutlineColor(sf::Color::White);
    exitButton.setOutlineThickness(1.0f);
    window.draw(exitButton);

    sf::Text exitText;
    exitText.setFont(font);
    exitText.setCharacterSize(17);
    exitText.setFillColor(sf::Color::White);
    exitText.setString(makeSfString("Выйти из игры"));
    exitText.setPosition(475.0f, 710.0f);
    window.draw(exitText);
}

void Game::run()
{
    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                {
                    window.close();
                }
                else if (gameState == 0)
                {
                    if (event.key.code == sf::Keyboard::Num1)
                    {
                        startGame(1);
                    }
                    else if (event.key.code == sf::Keyboard::Num2)
                    {
                        startGame(2);
                    }
                    else if (event.key.code == sf::Keyboard::Num3)
                    {
                        startGame(3);
                    }
                }
                else if (event.key.code == sf::Keyboard::R)
                {
                    startGame(difficulty);
                }
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                if (gameState == 0)
                {
                    int x = event.mouseButton.x;
                    int y = event.mouseButton.y;

                    if (x >= 210 && x <= 550 && y >= 310 && y <= 368)
                    {
                        startGame(1);
                    }
                    else if (x >= 210 && x <= 550 && y >= 388 && y <= 446)
                    {
                        startGame(2);
                    }
                    else if (x >= 210 && x <= 550 && y >= 466 && y <= 524)
                    {
                        startGame(3);
                    }
                    else if (x >= 270 && x <= 490 && y >= 560 && y <= 608)
                    {
                        window.close();
                    }
                }
                else
                {
                    handleMouse(event);
                }
            }
            else if (event.type == sf::Event::MouseButtonPressed && gameState != 0)
            {
                handleMouse(event);
            }
        }

        window.clear(sf::Color(45, 45, 45));

        if (gameState == 0)
        {
            drawMenu();
        }
        else
        {
            drawGame();
        }

        window.display();
    }
}
