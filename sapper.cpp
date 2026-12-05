#include "game.h"
#include <SFML/Graphics.hpp> 
#include <string> 

sf::View getLetterboxView(sf::View view, int windowWidth, int windowHeight) {
    float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
    float viewRatio = view.getSize().x / view.getSize().y;
    float sizeX = 1.0f;
    float sizeY = 1.0f;
    float posX = 0.0f;
    float posY = 0.0f;

    if (windowRatio > viewRatio) {
        sizeX = viewRatio / windowRatio;
        posX = (1.0f - sizeX) / 2.0f;
    } else {
        sizeY = windowRatio / viewRatio;
        posY = (1.0f - sizeY) / 2.0f;
    }

    view.setViewport(sf::FloatRect(posX, posY, sizeX, sizeY));
    return view;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 640), "game", sf::Style::Default);
	window.setFramerateLimit(30);
    sf::View view(sf::FloatRect(0.0f, 0.0f, 800.0f, 640.0f));
    window.setView(view);

    sf::Texture tileset;
    if (!tileset.loadFromFile("TileSet.png")) {
        return -1; 
    }
	
    sf::Texture MenuT;
    if (!MenuT.loadFromFile("Menut.png")) {
        return -1; 
    }
	
    sf::Font menuFont;
    if(!menuFont.loadFromFile("pixel.ttf")){
        return -1;
    }
	
    sf::Text menuText;
    menuText.setFont(menuFont);
    menuText.setCharacterSize(30);
    menuText.setPosition(657, 27);
    menuText.setFillColor(sf::Color::Red);
    int score = 0;
	
    sf::Text min;
    min.setFont(menuFont);
    min.setCharacterSize(30);
    min.setPosition(657, 100);
    min.setFillColor(sf::Color::Red);
    int m = 40;
	
    sf::Sprite menuSprite;
    menuSprite.setTexture(MenuT);
    menuSprite.setPosition(640, 0);
	
    sf::Sprite tile_ukryte;
    tile_ukryte.setTexture(tileset);
    tile_ukryte.setTextureRect(sf::IntRect(0, 0, 32, 32));

    sf::Sprite tile_puste;
    tile_puste.setTexture(tileset);
    tile_puste.setTextureRect(sf::IntRect(32, 0, 32, 32));

    sf::Sprite tile_1;
    tile_1.setTexture(tileset);
    tile_1.setTextureRect(sf::IntRect(64, 0, 32, 32));

    sf::Sprite tile_2;
    tile_2.setTexture(tileset);
    tile_2.setTextureRect(sf::IntRect(96, 0, 32, 32));
	
    sf::Sprite tile_3;
    tile_3.setTexture(tileset);
    tile_3.setTextureRect(sf::IntRect(0, 32, 32, 32));
	
    sf::Sprite tile_4;
    tile_4.setTexture(tileset);
    tile_4.setTextureRect(sf::IntRect(32, 32, 32, 32));

    sf::Sprite tile_5;
    tile_5.setTexture(tileset);
    tile_5.setTextureRect(sf::IntRect(64, 32, 32, 32));

    sf::Sprite tile_6;
    tile_6.setTexture(tileset);
    tile_6.setTextureRect(sf::IntRect(96, 32, 32, 32));

    sf::Sprite tile_7;
    tile_7.setTexture(tileset);
    tile_7.setTextureRect(sf::IntRect(0, 64, 32, 32));

    sf::Sprite tile_8;
    tile_8.setTexture(tileset);
    tile_8.setTextureRect(sf::IntRect(32, 64, 32, 32));

    sf::Sprite tile_mina;
    tile_mina.setTexture(tileset);
    tile_mina.setTextureRect(sf::IntRect(64, 64, 32, 32));

    sf::Sprite tile_flaga;
    tile_flaga.setTexture(tileset);
    tile_flaga.setTextureRect(sf::IntRect(96, 64, 32, 32));
	
    int sizex = 20;
    int sizey = 20;
    int mines = 40;
    int cellSize = 32;
    initMap(sizex, sizey, mines);
    doMines();
    initNumMine();
    bool firstClick = true;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::Resized) {
                view = getLetterboxView(view, event.size.width, event.size.height);
                window.setView(view);
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f worldPos = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                int x = static_cast<int>(worldPos.x / cellSize);
                int y = static_cast<int>(worldPos.y / cellSize);

                if (event.mouseButton.button == sf::Mouse::Left) {
                    if (x >= 0 && x < sizex && y >= 0 && y < sizey) {
                        if (isFlag(y, x)) {
                            removeFlag(y, x);
                            m++;
                        } else {
                            if (firstClick) {
                                safetyClick(y, x);
                                initNumMine();
                                firstClick = false;
                            }

                            if (!areLose(y, x)) {
                                openCell(y, x);
                                floodOpen();
                            }
                        }
                    }
                }

                if (event.mouseButton.button == sf::Mouse::Right) {
                    if (x >= 0 && x < sizex && y >= 0 && y < sizey) {
                        if (!isOpen(y, x)) {
                            doFlag(y, x);
                            m--;
                        } 
                        
                        if (areWin()) {
                            clearMines();
                            doMines();
                            initNumMine();
                            firstClick = true;
                            score++;
                            m = mines;
                        }
                    }
                }
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::R) {
                    clearMines();
                    doMines();
                    initNumMine();
                    firstClick = true;
                    m = mines;
                }
            }
        }
		
        window.clear();
		
        for (int y = 0; y < sizey; y++) {
            for (int x = 0; x < sizex; x++) {
                float screenX = static_cast<float>(x * cellSize);
                float screenY = static_cast<float>(y * cellSize);

                auto drawTile = [&](sf::Sprite& tile) {
                    tile.setPosition(screenX, screenY);
                    window.draw(tile);
                };

                if (isFlag(y, x)) {
                    drawTile(tile_flaga);
                }
                else if (!isOpen(y, x)) {
                    drawTile(tile_ukryte);
                } 
                else {
                    int value = cellValue(y, x);
                    if (value == -1) { drawTile(tile_mina); }
                    else if (value == 0) { drawTile(tile_puste); }
                    else if (value == 1) { drawTile(tile_1); }
                    else if (value == 2) { drawTile(tile_2); }
                    else if (value == 3) { drawTile(tile_3); }
                    else if (value == 4) { drawTile(tile_4); }
                    else if (value == 5) { drawTile(tile_5); }
                    else if (value == 6) { drawTile(tile_6); }
                    else if (value == 7) { drawTile(tile_7); }
                    else if (value == 8) { drawTile(tile_8); }
                }
            }
        }

        menuText.setString(std::to_string(score));
        min.setString(std::to_string(m));

        window.draw(menuSprite);
        window.draw(menuText);
        window.draw(min);
        window.display();
    }
    return 0;
}
