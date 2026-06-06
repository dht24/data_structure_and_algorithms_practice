#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

//判断分成 m 段，每段最大值为 n 是否可行
bool IsFeasible(int m, long long n, const std::vector<int> &t){
    long long s = 0;  //当前段的和
    int c = 1;  //当前已经分到第几段
    for(int u : t){
        if(u > n) return false;
        if (s + u > n) {
            s = 0;
            ++c;
        }
        s += u;
    }
    return c <= m;
}

int main() {
    int n, m;
    std::cin >> n >> m;   //n 个数，要分成 m 段
    std::vector<int> t(n);
    for (int i = 0; i < n; i ++){
        int k = 0;
        std::cin >> k;
        t[i] = k;
    }

    long long l = *std::max_element(t.begin(), t.end());
    long long r = std::accumulate(t.begin(), t.end(), 0LL);

    while(l < r){
        long long j = (l + r) / 2;
        if(IsFeasible(m, j, t)){
            r = j;
        }
        else{
            l = j + 1;
        }
    }

    std::cout << l << std::endl;

}

