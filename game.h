#pragma once
struct cell {
    int value = 0;
    bool is_open = false;
    bool is_flag = false;
};
#ifdef EXPORT_MY_DLL
    #define GAME_API __declspec(dllexport)
#else
    #define GAME_API __declspec(dllimport)
#endif
extern "C" {
    GAME_API void initMap(int r, int c, int mines);
    GAME_API void doMines();
    GAME_API void clearMines();
    GAME_API void initNumMine();
    GAME_API void safetyClick(int cx, int cy);
    GAME_API void openCell(int cx, int cy);
    GAME_API void doFlag(int cx, int cy);
    GAME_API void removeFlag(int cx, int cy);
    GAME_API void floodOpen();
    GAME_API bool areLose(int cx, int cy);
    GAME_API bool areWin();
    GAME_API bool isFlag(int cx, int cy);
    GAME_API bool isOpen(int cx, int cy);
    GAME_API int cellValue(int cx, int cy);
}
