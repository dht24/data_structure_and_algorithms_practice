#include <iostream>
#include <vector>

std::vector<std::vector<int>> adj_; // 邻接表
std::vector<int> visited_; // 访问标志

bool DFS(int u){
    visited_[u] = 1;
    for(int v : adj_[u]) {
        if(visited_[v] == 0){
            if(DFS(v)){
                return true;
            }       
        }
        else if (visited_[v] == 1){
            return true;
        }
       
    }
    visited_[u] = 2;
    return false;
}

// 全局DFS
bool DFSTraverse(){
    int n = adj_.size();
    visited_.assign(n, 0);
    for(int v = 1; v < n; v ++) {
        if(visited_[v] == 0) {
            if(DFS(v)){
                return true;
            }
        }
    }
    return false;
}

int main(){
    int T; // 数据组数
    std::cin >> T;
    for(int i = 0; i < T; i++){
        int n, m;  // 图的顶点数与边数
        std::cin >> n >> m;
        int a, b;  // 在 a 与 b 顶点间建立单向边
        adj_.assign(n + 1, {});
        for(int j = 0; j < m; j ++){
            std::cin >> a >> b;
            adj_[a].push_back(b);
        }

        bool have_circle = DFSTraverse();
        if(have_circle){
            std::cout << "No" << "\n";
        }
        else{
            std::cout << "Yes" << "\n";
        }
    }
    return 0;
}