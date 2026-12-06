#define ENUMS_HPP 1

enum class Dir : int {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

enum class Kind : int {
    APPLE,
    GRAPE,
    RAINBOW,
    MYSTERY,
    GPU,
    WAND,
    DIAMOND
};

enum class Status : int {
    START,
    INPUT_GRID_SIZE,
    RUNNING,
    PAUSED,
    GAME_OVER,
    HOW_TO_PLAY,
    QUIT
    // ...
};
