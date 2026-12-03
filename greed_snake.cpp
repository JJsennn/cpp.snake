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
bool createFood(const deque<point>& s) {
    if (s.size() >= WIDTH * HEIGHT) {
        return false;
    }
    while (true) {
        point candidate(
            rand() % WIDTH + 1,
            rand() % HEIGHT + 1
        );
        bool onSnake = false;
        for (const auto& body : s) {
            if (body == candidate) {
                onSnake = true;
                break;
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
        return createFood(s.body);
    }
    s.body.pop_back();
    return true;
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
void render(Snake s) {
    restoreset();
    vector<string> tmp = board;
    tmp[food.cury][food.curx] = '*';
    int headX = s.body.front().curx;
    int headY = s.body.front().cury;
    if (headX >= 0 && headX < WIDTH + 2 &&
        headY >= 0 && headY < HEIGHT + 2) {
        tmp[headY][headX] = '@';
    }
    for (size_t i = 1; i < s.body.size(); ++i) {
        int x = s.body[i].curx;
        int y = s.body[i].cury;
        tmp[y][x] = 'O';
    }
    for (const auto& row : tmp) {
        cout << row << '\n';
    }
    cout << '\n';
    cout << "Score: " << s.score << '\n';
    cout << "Control: W/A/S/D\n";
}
int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    initializeBoard();
    player.body.push_back({10, 10}); 
    player.body.push_back({9, 10});
    player.body.push_back({8, 10}); 
    cout<<"=======start=======\n";
    cout<<"Press any key to start!!!"<<'\n';
    _getch();
    system("cls");
    render(player);
    while (true) {
        readKey(player);
        bool hasEmptyCell = moveSnake(player);
        if (!isAlive(player)) {
            render(player);
            cout << "Game Over!\n";
            cout << "Final Score: " << player.score << '\n';
            break;
        }
        if (!hasEmptyCell) {
            render(player);
            cout << "You Win!\n";
            cout << "Final Score: " << player.score << '\n';
            break;
        }
        render(player);
        if((int)player.body.size()<30)Sleep(160-(int)player.body.size()*2);
        else Sleep(100);
    }
    cout<<"Press Space to exit";
    while(true){
        if(_kbhit()){
            char ch=static_cast<char>(_getch());
            if(ch==' ')
            break;
        }
    }
    return 0;
}