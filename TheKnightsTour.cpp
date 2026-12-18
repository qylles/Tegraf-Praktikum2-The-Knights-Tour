#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

const int N = 8;

int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
int dy[8] = {2, 1, -1, -2, -2, -1, 1, 2};

int board[N][N];
int startX, startY;
bool closedTour = false;

bool canMove(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < N && board[y][x] == 0;
}

int countOptions(int x, int y) {
    int count = 0;
    for (int k = 0; k < 8; k++)
        if (canMove(x + dx[k], y + dy[k])) count++;
    return count;
}

bool isKnightMove(int x1, int y1, int x2, int y2) {
    int a = abs(x1 - x2), b = abs(y1 - y2);
    return (a == 1 && b == 2) || (a == 2 && b == 1);
}

bool solve(int x, int y, int step) {
    board[y][x] = step;

    if (step == N * N) {
        if (!closedTour) return true;
        if (isKnightMove(x, y, startX, startY)) return true;
        board[y][x] = 0;
        return false;
    }

    int nextX[8], nextY[8], options[8], total = 0;
    for (int k = 0; k < 8; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (canMove(nx, ny)) {
            nextX[total] = nx;
            nextY[total] = ny;
            options[total] = countOptions(nx, ny);
            total++;
        }
    }

    for (int i = 0; i < total; i++)
        for (int j = i + 1; j < total; j++)
            if (options[j] < options[i]) {
                swap(options[i], options[j]);
                swap(nextX[i], nextX[j]);
                swap(nextY[i], nextY[j]);
            }

    for (int i = 0; i < total; i++)
        if (solve(nextX[i], nextY[i], step + 1)) return true;

    board[y][x] = 0;
    return false;
}

void printBoard() {
    cout << "\nKnight's path:\n\n";
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) cout << setw(4) << board[y][x];
        cout << "\n";
    }
}

void saveImage(const char* fileName) {
    const int S = 60;
    int px[N * N], py[N * N];
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            px[board[y][x] - 1] = x * S + S / 2;
            py[board[y][x] - 1] = y * S + S / 2;
        }

    ofstream f(fileName);
    f << "<svg xmlns='http://www.w3.org/2000/svg' width='" << N * S
      << "' height='" << N * S << "'>\n";
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++)
            f << "<rect x='" << x * S << "' y='" << y * S << "' width='" << S
              << "' height='" << S << "' fill='"
              << ((x + y) % 2 ? "#c8844a" : "#fbd9b0") << "'/>\n";

    f << "<polyline fill='none' stroke='black' stroke-width='3' points='";
    for (int i = 0; i < N * N; i++) f << px[i] << "," << py[i] << " ";
    if (closedTour) f << px[0] << "," << py[0];
    f << "'/>\n";

    f << "<circle cx='" << px[0] << "' cy='" << py[0] << "' r='9' fill='green'/>\n";
    f << "<circle cx='" << px[N * N - 1] << "' cy='" << py[N * N - 1]
      << "' r='9' fill='red'/>\n";
    f << "</svg>\n";
}

int main() {
    int mode;
    char col;
    int row;

    cout << "1 = Open tour, 2 = Closed tour: ";
    cin >> mode;
    closedTour = (mode == 2);

    cout << "Start square (example: a 8): ";
    cin >> col >> row;
    int userX = col - 'a';
    int userY = N - row;

    if (userX < 0 || userX >= N || userY < 0 || userY >= N) {
        cout << "Invalid square!\n";
        return 1;
    }

    if (closedTour) { startX = 3; startY = 4; }
    else            { startX = userX; startY = userY; }

    if (!solve(startX, startY, 1)) {
        cout << "No solution found.\n";
        return 0;
    }

    if (closedTour) {
        int shift = board[userY][userX] - 1;
        for (int y = 0; y < N; y++)
            for (int x = 0; x < N; x++)
                board[y][x] = (board[y][x] - 1 - shift + N * N) % (N * N) + 1;
    }

    printBoard();
    saveImage("route.svg");
    cout << "\nRoute image saved to route.svg\n";
    return 0;
}
