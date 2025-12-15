#include <iostream>

class ChessFigure {

public:
    ChessFigure(int x, int y);
    ~ChessFigure();
    bool is_alive();
    void move(int new_x, int new_y);

private:
    int x;
    int y;
    bool alive;
}

ChessFigure::ChessFigure(int x, int y) : x(x), y(y), alive(true) {
}

ChessFigure::~ChessFigure() {
}

bool ChessFigure::is_alive() {
    return this->alive;
}