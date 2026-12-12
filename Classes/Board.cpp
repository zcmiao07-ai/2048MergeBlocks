#include "Board.h"

#include <cstdlib>
#include <ctime>

// 小工具：把 line 里的 0 全部去掉，非 0 往前挤。例如 [0,2,0,4] -> [2,4]
static void compactLine(std::vector<int>& line) {
    std::vector<int> temp;
    for (int i = 0; i < (int)line.size(); i++) {
        if (line[i] != 0) {
            temp.push_back(line[i]);
        }
    }
    while ((int)temp.size() < (int)line.size()) {
        temp.push_back(0);
    }
    line = temp;
}

Board::Board(int rows, int cols) : _rows(rows), _cols(cols) {
    reset();
}

void Board::reset() {
    _cells.assign(_rows, std::vector<int>(_cols, 0));
}

int Board::getCell(int row, int col) const {
    if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
        return 0;
    }
    return _cells[row][col];
}

void Board::setCell(int row, int col, int value) {
    if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
        return;
    }
    _cells[row][col] = value;
}

bool Board::hasEmptyCell() const {
    for (int r = 0; r < _rows; r++) {
        for (int c = 0; c < _cols; c++) {
            if (_cells[r][c] == 0) {
                return true;
            }
        }
    }
    return false;
}

SpawnEvent Board::spawnRandom() {
    SpawnEvent event;
    if (!hasEmptyCell()) {
        return event;   // row / col 保持 -1，表示没生成
    }

    // 第一次用到随机数时播种，避免每次运行序列一样。
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned)time(nullptr));
        seeded = true;
    }

    // 把所有空格收集起来，再随机挑一个。
    std::vector<std::pair<int, int>> empty_cells;
    for (int r = 0; r < _rows; r++) {
        for (int c = 0; c < _cols; c++) {
            if (_cells[r][c] == 0) {
                empty_cells.push_back(std::make_pair(r, c));
            }
        }
    }

    int index = rand() % (int)empty_cells.size();
    int row = empty_cells[index].first;
    int col = empty_cells[index].second;

    // 90% 出 2，10% 出 4。
    int value = (rand() % 10 == 0) ? 4 : 2;
    _cells[row][col] = value;

    event.row = row;
    event.col = col;
    event.value = value;
    return event;
}

bool Board::canMove() const {
    if (hasEmptyCell()) {
        return true;
    }
    // 满了也可能还能合并：上下左右有任何一对相邻相同数字就还有得走。
    for (int r = 0; r < _rows; r++) {
        for (int c = 0; c < _cols; c++) {
            if (c + 1 < _cols && _cells[r][c] == _cells[r][c + 1]) {
                return true;
            }
            if (r + 1 < _rows && _cells[r][c] == _cells[r + 1][c]) {
                return true;
            }
        }
    }
    return false;
}

// ============================================================
//  这是整个项目最核心的函数，由成员 A 实现。
//  下面把步骤拆开了，照着一步步填就行。
// ============================================================
bool Board::move(Direction direction, MoveResult& result) {
    result = MoveResult();

    // 步骤 1：先把当前棋盘拷一份，用来判断"这次移动到底有没有变化"。
    //         std::vector<std::vector<int>> before = _cells;

    // 步骤 2：拿到要处理的行数（上下移动）或列数（左右移动）。
    //         一共 _rows 行 / _cols 列，逐个处理。

    // 步骤 3：对每一行（或每一列），把数字按"移动方向"的顺序取出来放进 line。
    //         比如向左移动，就按 左->右 的顺序取；
    //         向右移动，按 右->左 的顺序取（这样同一套合并代码能复用）。

    // 步骤 4：调 compactLine(line) 把 0 挤掉。

    // 步骤 5：从前往后扫，遇到相邻两个相同就合并：
    //         for (int i = 0; i + 1 < (int)line.size(); i++) {
    //             if (line[i] != 0 && line[i] == line[i + 1]) {
    //                 line[i] = line[i] * 2;
    //                 line[i + 1] = 0;
    //                 result.score_gained += line[i];
    //                 if (line[i] == target_value 时) result.reached_target = true;
    //                 i++;   // 关键：跳过刚生成的新数字，防止一次移动里重复合并
    //             }
    //         }
    //         合并完再 compactLine(line) 一次，把新出现的 0 挤到后面。

    // 步骤 6：把 line 按原来的方向写回棋盘。

    // 步骤 7：跑完所有行/列后，和 before 比较：
    //         result.changed = (_cells != before);
    //         如果没变，直接 return false —— 无效移动不生成方块、不加分。

    // 步骤 8：有效移动才继续：
    //         result.spawned = spawnRandom();
    //         result.game_over = !canMove();

    return result.changed;
}
