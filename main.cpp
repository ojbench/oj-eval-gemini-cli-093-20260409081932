#include <iostream>
#include <vector>
#include <string>
#include <cstring>

using namespace std;

int main() {
    int map[10][10];
    int start_r = -1, start_c = -1;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (!(cin >> map[i][j])) return 0;
            if (map[i][j] == 4) {
                start_r = i;
                start_c = j;
            }
        }
    }

    if (start_r == -1) return 0;

    int r = start_r;
    int c = start_c;
    int dir = 0; // 0: UP, 1: RIGHT, 2: DOWN, 3: LEFT
    int dr[] = {-1, 0, 1, 0};
    int dc[] = {0, 1, 0, -1};

    int score = 0;
    bool visited[10][10][4];
    memset(visited, 0, sizeof(visited));

    while (true) {
        visited[r][c][dir] = true;

        int next_dirs[4] = {
            (dir + 1) % 4, // Right
            dir,           // Straight
            (dir + 3) % 4, // Left
            (dir + 2) % 4  // U-turn
        };

        int next_r = -1, next_c = -1, next_dir = -1;
        for (int i = 0; i < 4; ++i) {
            int ndir = next_dirs[i];
            int nr = r + dr[ndir];
            int nc = c + dc[ndir];
            if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && map[nr][nc] > 0) {
                next_r = nr;
                next_c = nc;
                next_dir = ndir;
                break;
            }
        }

        if (next_dir == -1) {
            cout << "Silly Pacman" << endl;
            return 0;
        }

        r = next_r;
        c = next_c;
        dir = next_dir;

        if (map[r][c] == 3) {
            score -= 500;
            cout << score << endl;
            return 0;
        } else if (map[r][c] == 2) {
            score += 2;
            map[r][c] = 1;
            memset(visited, 0, sizeof(visited));
        } else if (visited[r][c][dir]) {
            cout << "Silly Pacman" << endl;
            return 0;
        }
    }

    return 0;
}
