#include <stdio.h>


// 四个方向：水平、垂直、左上-右下、右上-左下
int dx[] = {1, 0, 1, 1};
int dy[] = {0, 1, 1, -1};

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        char board[25][25];
        for (int i = 0; i < n; i++) {
            scanf("%s", board[i]);
        }

        // 标记是否有一方获胜
        int win = 0;
        char winner = 0;

        // 遍历棋盘上的每个格子
        for (int i = 0; i < n && !win; i++) {
            for (int j = 0; j < n && !win; j++) {
                if (board[i][j] == '.') continue; // 空的跳过

                // 检查四个方向
                for (int k = 0; k < 4; k++) {
                    int cnt = 1;
                    int x = i + dx[k];
                    int y = j + dy[k];

                    // 沿着方向数连续相同的棋子
                    while (x >= 0 && x < n && y >= 0 && y < n && board[x][y] == board[i][j]) {
                        cnt++;
                        x += dx[k];
                        y += dy[k];
                    }

                    // 达到5个及以上则获胜
                    if (cnt >= 5) {
                        win = 1;
                        winner = board[i][j];
                        break;
                    }
                }
            }
        }

        if (win) {
            if (winner == 'B') printf("Black\n");
            else printf("White\n");
        } else {
            printf("Not so fast\n");
        }
    }
    return 0;
}