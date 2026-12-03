#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <utility>
#include <conio.h>
#include <windows.h>
using namespace std;
constexpr int WIDTH = 20;
constexpr int HEIGHT = 20;
//游戏场景
vector<string> board(HEIGHT + 2, string(WIDTH + 2, ' '));
//蛇的各个节点
struct point {
    int curx;
    int cury;
    point() : curx(0), cury(0) {}
    point(int x_, int y_) : curx(x_), cury(y_) {}
    bool operator==(const point& other) const {
        return curx == other.curx && cury == other.cury;
    }
};
struct Snake {
    deque<point> body;
    int direction = 0;
    int score = 0;
};
Snake player;
Snake ai;
point food(15, 10);
//方向控制
const pair<int, int> movemod[4] = {
    {1, 0},
    {0, 1},
    {-1, 0},
    {0, -1}
};
//游戏场景初始渲染
void initializeBoard() {
    for (int i = 0; i < WIDTH + 2; ++i) {
        board[0][i] = '#';
        board[HEIGHT + 1][i] = '#';
    }
    for (int i = 0; i < HEIGHT + 2; ++i) {
        board[i][0] = '#';
        board[i][WIDTH + 1] = '#';
    }
}
//接受键盘输入（非阻塞）
void readKey(Snake &s) {
    if (!_kbhit()) {
        return;
    }
    char choose = static_cast<char>(_getch());
    int newDirection = s.direction;
    switch (choose) {
        case 'd':newDirection = 0;break;
        case 's':newDirection = 1;break;
        case 'a':newDirection = 2;break;
        case 'w':newDirection = 3;break;
        default:
            return;
    }
    if (s.body.size() >= 2 && newDirection == (s.direction + 2) % 4) {
        return;
    }
    s.direction = newDirection;
}
//食物被吃后重新生成
bool createFood(const deque<point>& body1,const deque<point>& body2) {
    if (body1.size() + body2.size() >= WIDTH * HEIGHT) {
        return false;
    }
    while (true) {
        point candidate(
            rand() % WIDTH + 1,
            rand() % HEIGHT + 1
        );
        bool onSnake = false;
        for (const auto& body : body1) {
            if (body == candidate) {
                onSnake = true;
                break;
            }
        }
        if (!onSnake) {
            for (const auto& body : body2) {
                if (body == candidate) {
                    onSnake = true;
                    break;
                }
            }
        }
        if (!onSnake) {
            food = candidate;
            return true;
        }
    }
}
bool moveSnake(Snake& s) {
    point next = s.body.front();
    next.curx += movemod[s.direction].first;
    next.cury += movemod[s.direction].second;
    s.body.push_front(next);
    if (s.body.front() == food) {
        s.score += 10;
        return true;
    }
    s.body.pop_back();
    return false;
}
bool isOnSnake(point p, const deque<point>& body) {
    for (const auto& part : body) {
        if (part == p) {
            return true;
        }
    }
    return false;
}
//ai行动算法
int chooseAIDirection(const Snake& ai, const Snake& player) {
    int bestDirection = ai.direction;
    int bestDistance = 1000000;
    for (int newDirection = 0;newDirection < 4;++newDirection) {
        if (ai.body.size() >= 2 &&
            newDirection == (ai.direction + 2) % 4) {
            continue;
        }
        point next = ai.body.front();
        next.curx += movemod[newDirection].first;
        next.cury += movemod[newDirection].second;
        if (next.curx < 0 || next.curx >= WIDTH + 2 ||
            next.cury < 0 || next.cury >= HEIGHT + 2) {
            continue;
        }
        if (board[next.cury][next.curx] == '#') {
            continue;
        }
        if (isOnSnake(next, ai.body) ||
            isOnSnake(next, player.body)) {
            continue;
        }
        int distance =abs(next.curx - food.curx) +abs(next.cury - food.cury);
        if (distance < bestDistance) {bestDistance = distance;bestDirection = newDirection;}
    }
    return bestDirection;
}
//判断是否存活
bool isAlive(Snake &s) {
    int x = s.body.front().curx;
    int y = s.body.front().cury;
    if (x < 0 || x >= WIDTH + 2 ||
        y < 0 || y >= HEIGHT + 2) {
        return false;
    }
    if (board[y][x] == '#') {
        return false;
    }
    for (size_t i = 1; i < s.body.size(); ++i) {
        if (s.body.front() == s.body[i]) {
            return false;
        }
    }
    return true;
}
//重置光标位置，减少闪烁
void restoreset(){
    HANDLE hconsole=GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position={0,0};
    SetConsoleCursorPosition(hconsole,position);
}
//游戏渲染
void render(const Snake& player, const Snake& ai) {
    restoreset();
    vector<string> tmp = board;
    tmp[food.cury][food.curx] = '*';
    //玩家
    int playerHeadX = player.body.front().curx;
    int playerHeadY = player.body.front().cury;
    if (playerHeadX >= 0 && playerHeadX < WIDTH + 2 &&
        playerHeadY >= 0 && playerHeadY < HEIGHT + 2) {
        tmp[playerHeadY][playerHeadX] = '@';
    }
    for (size_t i = 1; i < player.body.size(); ++i) {
        int x = player.body[i].curx;
        int y = player.body[i].cury;
        tmp[y][x] = 'O';
    }
    //ai
    int aiHeadX = ai.body.front().curx;
    int aiHeadY = ai.body.front().cury;
    if (aiHeadX >= 0 && aiHeadX < WIDTH + 2 &&
        aiHeadY >= 0 && aiHeadY < HEIGHT + 2) {
        tmp[aiHeadY][aiHeadX] = 'A';
    }
    for (size_t i = 1; i < ai.body.size(); ++i) {
        int x = ai.body[i].curx;
        int y = ai.body[i].cury;
        tmp[y][x] = 'X';
    }
    for (const auto& row : tmp) {
        cout << row << '\n';
    }
    cout << '\n';
    cout << "Player Score: " << player.score << '\n';
    cout << "AI Score: " << ai.score << '\n';
    cout << "Control: W/A/S/D\n";
}
int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    initializeBoard();
    player.body.push_back({10, 10});
    player.body.push_back({9, 10});
    player.body.push_back({8, 10});
    player.direction = 0;
    ai.body.push_back({10, 15});
    ai.body.push_back({11, 15});
    ai.body.push_back({12, 15});
    ai.direction = 2;
    cout << "=======start=======\n";
    cout << "Press any key to start!!!\n";
    _getch();
    system("cls");
    render(player, ai);
    while (true) {
        readKey(player);
        bool playerAte = moveSnake(player);
        bool aiAte = false;
    if (isAlive(ai)) {
    ai.direction = chooseAIDirection(ai, player);
    aiAte = moveSnake(ai);
    }
bool playerAlive =isAlive(player) &&!isOnSnake(player.body.front(), ai.body);
        if (!playerAlive) {
            render(player, ai);
            cout << "Player Final Score: "
                 << player.score << '\n';
            cout << "AI Final Score: "
                 << ai.score << '\n';

            break;
        }
        if (playerAte || aiAte) {
            bool hasEmptyCell =
                createFood(player.body, ai.body);
            if (!hasEmptyCell) {
                render(player, ai);
                cout << "No empty cell!\n";
                break;
            }
        }
        render(player, ai);
        if ((int)player.body.size() < 20) {
            Sleep(160 - (int)player.body.size()*2);
        } else {
            Sleep(110);
        }
    }
    cout << "Press Space to exit";
    while (true) {
        if (_kbhit()) {
            char ch = static_cast<char>(_getch());
            if (ch == ' ') {
                break;
            }
        }
        Sleep(10);
    }

    return 0;
}