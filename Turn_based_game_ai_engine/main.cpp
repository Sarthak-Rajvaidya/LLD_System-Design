
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Forward declarations
class Board{

};

class Player{

};

class Move{

};

class GameResult{

};

Board start(){
    return Board();
}

void move(Board& board, Player& player, const Move& move);

GameResult iscomplete(const Board& board);

class TicTactoe : public Board{

}



int main() {

    return 0;
}
