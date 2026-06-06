#include <iostream>
#include <tuple>
#include <vector>
#include <queue>
#include <utility>
#include <functional>

class Graph{
    private:
    std::vector<std::vector<std::tuple<int, int>>> adj_;
    std::priority_queue<
    std::pair<int, int>,
    std::vector<std::pair<int, int>>,
    std::greater<std::pair<int, int>>> pq;
    std::vector<int> dist_;
    std::vector<int> fixed_;

    public:
    Graph() {  //建图，n点m边
        int m, n;
        std::cin >> n >> m;
        adj_.resize(n + 1);
        for (int i = 0; i < m; i ++) {
            int u, v ,w;
            std::cin >> u >> v >> w;
            adj_[u].push_back(std::make_tuple(v, w));
        }
    }

    void Dijkstra(int s) {
        int n = adj_.size();
        fixed_.assign(n, 0);
        dist_.assign(n, -1);
        dist_[s] = 0;
        pq.push({0, s});
        
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (fixed_[u] == 1) continue;
            fixed_[u] = 1;
            for (const auto&[v, w] : adj_[u]){
                if(!fixed_[v] && (dist_[v] == -1 || dist_[u] + w < dist_[v])){
                    dist_[v] = dist_[u] + w;
                    pq.push({dist_[v], v});
                }

            }
        }

        for(int i = 1; i < n; i ++){
            if(dist_[i] != -1) {
            std::cout<< dist_[i] << "\n";
            }
            else{
                std::cout<< "INF\n";
            }
        }
        
    }
};

int main() {
    Graph g;
    g.Dijkstra(1);
}