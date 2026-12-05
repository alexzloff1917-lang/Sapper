#include <iostream>
#include <vector>
#include <random>
#include <cstdlib>
#include <ctime>
#include "game.h"

int cr = 0;
int cc = 0;
int tm = 0;

std::vector<std::vector<cell>> game;

extern "C" {

GAME_API void initMap(int r, int c, int mines) {
    cr = r;
    cc = c;
    tm = mines;
    game = std::vector<std::vector<cell>>(cr, std::vector<cell>(cc));
}

GAME_API void doMines() {
    std::srand(std::time(nullptr));
    for (int i = 0; i < tm; i++) {
        int r = rand() % cr;
        int c = rand() % cc;
        if (game[r][c].value != -1) {
            game[r][c].value = -1;
        } else {
            i--;
        }
    }
}

GAME_API void clearMines() {
    game.assign(cr, std::vector<cell>(cc));
}

GAME_API void initNumMine() {
    for (int i = 0; i < cr; i++) {
        for (int i1 = 0; i1 < cc; i1++) {
            if (game[i][i1].value == -1) {
                continue;
            }
            int count = 0;
            for (int x = i - 1; x <= i + 1; x++) {
                for (int y = i1 - 1; y <= i1 + 1; y++) {
                    if (x >= 0 && x < cr && y >= 0 && y < cc) {
                        if (game[x][y].value == -1) {
                            count++;
                        }
                    }
                }
            }
            game[i][i1].value = count;
        }
    }
}

bool hasMinesInZone(int cx, int cy) {
    for (int i = cx - 1; i <= cx + 1; i++) {
        for (int i1 = cy - 1; i1 <= cy + 1; i1++) {
            if (i >= 0 && i < cr && i1 >= 0 && i1 < cc) {
                if (game[i][i1].value == -1) {
                    return true;
                }
            }
        }
    }
    return false;
}

GAME_API void safetyClick(int cx, int cy) {
    while (hasMinesInZone(cx, cy)) {
        clearMines();
        doMines();
        initNumMine();
    }
    
    for (int i = cx - 1; i <= cx + 1; i++) {
        for (int i1 = cy - 1; i1 <= cy + 1; i1++) {
            if (i >= 0 && i < cr && i1 >= 0 && i1 < cc) {
                game[i][i1].is_open = true;
            }
        }
    }
    floodOpen();
}

GAME_API bool areLose(int cx, int cy) {
    if (game[cx][cy].value == -1) {
        for (int i = 0; i < cr; i++) {
            for (int i1 = 0; i1 < cc; i1++) {
                if (game[i][i1].value == -1) {
                    game[i][i1].is_open = true;
                }
            }
        }
        return true;
    }
    return false;
}

GAME_API bool areWin() {
    int openedCells = 0;
    int totalSafeCells = (cr * cc) - tm;
    for (int i = 0; i < cr; i++) {
        for (int i1 = 0; i1 < cc; i1++) {
            if (game[i][i1].is_open && game[i][i1].value != -1) {
                openedCells++;
            }
        }
    }
    return openedCells == totalSafeCells;
}

GAME_API void openCell(int cx, int cy) {
    game[cx][cy].is_open = true;
}

GAME_API void doFlag(int cx, int cy) {
    game[cx][cy].is_flag = true;
}

GAME_API void removeFlag(int cx, int cy) {
    game[cx][cy].is_flag = false;
}

GAME_API int cellValue(int cx, int cy) {
    return game[cx][cy].value;
}

GAME_API bool isFlag(int cx, int cy) {
    return game[cx][cy].is_flag;
}

GAME_API bool isOpen(int cx, int cy) {
    return game[cx][cy].is_open;
}

GAME_API void floodOpen() {
    bool change = true;
    while (change) {
        change = false;
        for (int i = 0; i < cr; i++) {
            for (int i1 = 0; i1 < cc; i1++) {
                if (game[i][i1].is_open && game[i][i1].value == 0) {
                    for (int x = i - 1; x <= i + 1; x++) {
                        for (int y = i1 - 1; y <= i1 + 1; y++) {
                            if (x >= 0 && y >= 0 && x < cr && y < cc) {
                                if (!game[x][y].is_open && !game[x][y].is_flag) {
                                    game[x][y].is_open = true;
                                    change = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

}
