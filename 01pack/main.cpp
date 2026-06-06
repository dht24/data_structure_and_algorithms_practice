#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <ranges>

int main() {
    int n, m; // 物品个数n，背包容量m
    std::cin >> n >> m;
    std::vector<std::tuple<int, int>> items(n); // 物品重量w_i, 价值v_i
    for (int i = 0; i < n; i ++){
        int w, v;
        std::cin >> w >> v;
        items[i] = std::make_tuple(w, v);
    }

    std::vector<std::vector<int>> f(n + 1, std::vector<int>(m + 1));
    f[0][0] = 0;
    for (int i = 0; i < n; i ++) {
        auto [w, v] = items[i];
        for (int j = 0; j <= m; j ++) {
            f[i + 1][j] = f[i][j];
            if (j >= w) {
                f[i + 1][j] = std::max(f[i + 1][j], f[i][j-w] + v);
            }
        }
    }
    std::cout << f[n][m] << "\n"; 

}