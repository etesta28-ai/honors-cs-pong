#include <iostream>
#include <thread>
#include <chrono>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

using namespace std;

const int width = 40;
const int height = 20;

int ballX, ballY;
int ballDirX, ballDirY;
int paddle1Y, paddle2Y;
bool running = true;

void enableRawMode();
void disableRawMode();
bool kbhit();
char getch();

void Setup() {
    ballX = width / 2;
    ballY = height / 2;
    ballDirX = -1;
    ballDirY = -1;
    paddle1Y = height / 2 - 2;
    paddle2Y = height / 2 - 2;
}

void Input() {
    if (kbhit()) {
        char ch = getch();
        switch (ch) {
        case 'w': paddle1Y--; break;
        case 's': paddle1Y++; break;
        case 'o': paddle2Y--; break;
        case 'l': paddle2Y++; break;
        case 'x': running = false; break;
        }
    }
}

void Logic() {
    ballX += ballDirX;
    ballY += ballDirY;

    if (ballY <= 0 || ballY >= height - 1)
        ballDirY *= -1;

    if (ballX == 1 && ballY >= paddle1Y && ballY < paddle1Y + 4)
        ballDirX *= -1;

    if (ballX == width - 2 && ballY >= paddle2Y && ballY < paddle2Y + 4)
        ballDirX *= -1;

    if (ballX <= 0 || ballX >= width - 1)
        Setup();
}

void Draw() {
    system("clear");

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (x == 0 || x == width - 1) cout << "#";
            else if (x == ballX && y == ballY) cout << "O";
            else if (x == 1 && y >= paddle1Y && y < paddle1Y + 4) cout << "|";
            else if (x == width - 2 && y >= paddle2Y && y < paddle2Y + 4) cout << "|";
            else cout << " ";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;
}

int main() {
    enableRawMode();
    Setup();

    while (running) {
        Input();
        Logic();
        Draw();
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    disableRawMode();
    return 0;
}


void enableRawMode() {
    termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

void disableRawMode() {
    termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

bool kbhit() {
    int oldFlags = fcntl(STDIN_FILENO, F_GETFL);
    fcntl(STDIN_FILENO, F_SETFL, oldFlags | O_NONBLOCK);

    char ch;
    bool pressed = read(STDIN_FILENO, &ch, 1) > 0;

    fcntl(STDIN_FILENO, F_SETFL, oldFlags);

    if (pressed)
        ungetc(ch, stdin);

    return pressed;
}

char getch() {
    char ch;
    read(STDIN_FILENO, &ch, 1);
    return ch;
}
