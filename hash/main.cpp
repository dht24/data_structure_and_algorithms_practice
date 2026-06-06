#include <bits/stdc++.h>
#include <unordered_map>
#include <functional>
using namespace std;

// 使用缓冲区的快速输入输出
namespace FastIO {
    const int BUF_SIZE = 1 << 20;
    char input_buf[BUF_SIZE], output_buf[BUF_SIZE];
    int input_pos = 0, input_len = 0, output_pos = 0;

#ifdef ONLINE_JUDGE
    inline char next_char() {
        if (input_pos == input_len) {
            input_pos = 0;
            input_len = fread(input_buf, 1, BUF_SIZE, stdin);
            if (input_len == 0) return EOF;
        }
        return input_buf[input_pos++];
    }
#else
    inline char next_char() { return getchar(); }
#endif

    inline void write_char(char c) {
        if (output_pos == BUF_SIZE) {
            fwrite(output_buf, 1, BUF_SIZE, stdout);
            output_pos = 0;
        }
        output_buf[output_pos++] = c;
    }

    template<typename T>
    inline void read_int(T &x) {
        x = 0; char ch = next_char(); bool neg = false;
        while (!isdigit(ch)) { if (ch == '-') neg = true; ch = next_char(); }
        while (isdigit(ch)) { x = x * 10 + (ch - '0'); ch = next_char(); }
        if (neg) x = -x;
    }

    inline void read_str(char *s) {
        char ch = next_char();
        while (isspace(ch)) ch = next_char();
        while (!isspace(ch) && ch != EOF) {
            *s++ = ch;
            ch = next_char();
        }
        *s = '\0';
    }

    template<typename T>
    inline void write_int(T x) {
        if (x < 0) { write_char('-'); x = -x; }
        char s[20]; int p = 0;
        if (x == 0) s[p++] = '0';
        while (x) { s[p++] = x % 10 + '0'; x /= 10; }
        while (p--) write_char(s[p]);
    }

    inline void write_str(const char *s) {
        while (*s) write_char(*s++);
    }

    inline void flush() {
        fwrite(output_buf, 1, output_pos, stdout);
        output_pos = 0;
    }
} // namespace FastIO
using namespace FastIO;


// 自定义哈希函数
struct MyHash {
    std::size_t operator()(uint64_t x) const {
        x ^= 0x9e3779b97f4a7c15ULL;
        x *= 1000000007ULL;
        return x;
    }
};

std::unordered_map<uint64_t, int, MyHash> mp;

void handle_put(uint64_t x, int y) {
    mp[x] = y;
}

void handle_get(uint64_t x) {
    auto it = mp.find(x);
    if (it == mp.end()) {
    // 没找到
    write_str("null\n");
    } else {
    // 找到了
    write_int(it->second);
    write_char('\n');

}

}

void handle_del(uint64_t x) {
    mp.erase(x);
}

int main() {
    int Q;
    read_int(Q);

    char op[10];
    uint64_t x;
    int y;

    while (Q--) {
        read_str(op);
        if (op[0] == 'p') {
            read_int(x);
            read_int(y);
            handle_put(x, y);
        } else if (op[0] == 'g') {
            read_int(x);
            handle_get(x);
        } else if (op[0] == 'd') {
            read_int(x);
            handle_del(x);
        }
    }

    flush();  // 刷新输出缓冲区
    return 0;
}
