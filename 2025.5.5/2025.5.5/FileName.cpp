#include <graphics.h>
#include <time.h>
#include <vector>
#include <algorithm>

using namespace std;

struct Cell {
    int imgIndex;
    bool revealed;
    int x, y;
};

const int WIDTH = 640;
const int HEIGHT = 480;
const int GRID_SIZE = 3;
const int CELL_WIDTH = WIDTH / GRID_SIZE;
const int CELL_HEIGHT = HEIGHT / GRID_SIZE;

enum GameState { PLAYING, WIN, LOSE };

void InitializeCells(vector<Cell>& cells) {
    vector<int> indices;
    for (int i = 0; i < 3; ++i) {
        indices.insert(indices.end(), 3, i);
    }
    random_shuffle(indices.begin(), indices.end());

    cells.clear();
    for (int i = 0; i < GRID_SIZE * GRID_SIZE; ++i) {
        int row = i / GRID_SIZE;
        int col = i % GRID_SIZE;
        cells.push_back({
            indices[i],
            false,
            col * CELL_WIDTH,
            row * CELL_HEIGHT
            });
    }
}

void DrawGame(const vector<Cell>& cells, const vector<IMAGE>& images) {
    BeginBatchDraw();
    cleardevice();

    for (const auto& cell : cells) {
        if (cell.revealed) {
            putimage(cell.x + 2, cell.y + 2, &images[cell.imgIndex]);
        }
        else {
            setfillcolor(RGB(160, 160, 160));
            solidrectangle(cell.x + 2, cell.y + 2,
                cell.x + CELL_WIDTH - 2,
                cell.y + CELL_HEIGHT - 2);
        }
    }
    EndBatchDraw();
}

bool CheckWin(const vector<int>& revealed) {
    int counts[3] = { 0 };
    for (int idx : revealed) {
        if (++counts[idx] >= 3) return true;
    }
    return false;
}

void ShowEndScreen(GameState state) {
    setbkmode(TRANSPARENT);

    // 胜利界面
    if (state == WIN) {
        setfillcolor(HSVtoRGB(120.0f, 0.6f, 0.9f));
        solidrectangle(200, 180, 440, 300);
        settextstyle(48, 0, _T("微软雅黑"));
        settextcolor(RGB(0, 128, 0));
        outtextxy(260, 200, _T("胜利！"));
    }
    // 失败界面
    else {
        setfillcolor(HSVtoRGB(0.0f, 0.7f, 0.9f));
        solidrectangle(200, 180, 440, 300);
        settextstyle(48, 0, _T("微软雅黑"));
        settextcolor(RGB(128, 0, 0));
        outtextxy(260, 200, _T("失败！"));
    }

    settextstyle(24, 0, _T("宋体"));
    settextcolor(WHITE);
    outtextxy(260, 300, _T("点击任意位置退出"));
    FlushBatchDraw();
}

int main() {
    initgraph(WIDTH, HEIGHT);
    srand(static_cast<unsigned>(time(nullptr)));

    const TCHAR* imgPaths[] = {
        _T("D:\\屏幕截图 2025-05-05 132933.png"),
        _T("D:\\屏幕截图 2025-05-05 132937.png"),
        _T("D:\\屏幕截图 2025-05-05 132941.png")
    };

    vector<IMAGE> images(3);
    for (int i = 0; i < 3; ++i) {
        loadimage(&images[i], imgPaths[i],
            CELL_WIDTH - 4,
            CELL_HEIGHT - 4);
    }

    vector<Cell> cells;
    vector<int> revealed;
    GameState gameState = PLAYING;
    int clickCount = 0;

    InitializeCells(cells);
    DrawGame(cells, images);

    while (true) {
        // 处理游戏进行中的点击
        if (gameState == PLAYING && MouseHit()) {
            MOUSEMSG msg = GetMouseMsg();
            if (msg.uMsg == WM_LBUTTONDOWN) {
                int col = msg.x / CELL_WIDTH;
                int row = msg.y / CELL_HEIGHT;
                if (col >= GRID_SIZE || row >= GRID_SIZE) continue;

                int index = row * GRID_SIZE + col;
                if (!cells[index].revealed) {
                    cells[index].revealed = true;
                    revealed.push_back(cells[index].imgIndex);
                    clickCount++;

                    if (CheckWin(revealed)) {
                        gameState = WIN;
                    }
                    else if (clickCount >= 5) {
                        gameState = LOSE;
                    }

                    DrawGame(cells, images);
                }
            }
        }

        // 处理游戏结束后的点击
        if (gameState != PLAYING) {
            ShowEndScreen(gameState);

            // 等待任意点击
            while (true) {
                if (MouseHit()) {
                    MOUSEMSG msg = GetMouseMsg();
                    if (msg.uMsg == WM_LBUTTONDOWN) {
                        break;
                    }
                }
                Sleep(10);
            }
            break;
        }

        Sleep(10);
    }

    closegraph();
    return 0;
}