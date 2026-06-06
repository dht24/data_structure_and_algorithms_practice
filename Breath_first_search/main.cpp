#include<iostream>
#include<queue>
#include<tuple>
#include<vector>

int main(){
    // 读入迷宫地形
    int n, m; 
    std::cin >> n >> m;
    std::vector<std::vector<int>> maze(n, std::vector<int>(m));
    
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            int t;
            std::cin >> t;      // 输入 0 表示空格，1 表示障碍
            maze[i][j] = t - 2; // 存储 -2 表示空格（待访问），-1 表示障碍
        }
    }

    // 初始化队列，tuple 是表示元组的类 (x坐标，y坐标，步数)
    std::queue<std::tuple<int, int, int>> q;
    
    // 加入入口，emplace 效率更高
    q.emplace(0, 0, 0); // 等价于 q.push(std::make_tuple(0, 0, 0))

    // 使用队列进行探索
    while(!q.empty()){
        // 获取当前探索位置及步数
        auto [x, y, d] = q.front();
        q.pop();

        // 检查边界或是否已访问/是障碍
        // 如果出界，或者该格子不是 -2 (即不是未探索的空格)，则跳过
        if(x < 0 || x >= n || y < 0 || y >= m || maze[x][y] != -2){ 
            continue;
        }

        maze[x][y] = d;                 // 记录到达该格子的最少步数 (同时标记为已访问)
        
        if(x == n - 1 && y == m - 1){   // 到达出口
            break;
        }

        // 加入下一步可能探索的位置 (上下左右四个方向)
        q.emplace(x + 1, y, d + 1);
        q.emplace(x - 1, y, d + 1);
        q.emplace(x, y + 1, d + 1);
        q.emplace(x, y - 1, d + 1);
    }

    // 输出到达右下角的最少步数
    std::cout << maze[n - 1][m - 1] << std::endl;
}