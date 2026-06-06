#include <stdio.h>
#include <stdbool.h>

struct Record {
    char letters[7];   // 小写字母序列，最多6个字符 + '\0'
    int first;         // 0 或 1
    int second;        // 0 ~ 4
    char number[31];   // 数字序列，最多30位 + '\0'
    int number_len;    // 数字序列长度
};

// 自定义字符串长度计算
int my_lenstr(const char *s) {
    int len = 0;
    while (s[len]) len++;
    return len;
}

//自定义字符串比较函数
int my_cmpstr(const char *a, const char *b) {
    while (*a && *b && *a == *b) { a++; b++; }
    return *a - *b;
}

//对结构体进行比较
bool Sort(Record a, Record b) {
    // 1. 比较 letters（字典序）
    for (int i = 0; i < 7; i++) {
        if (a.letters[i] == '\0' && b.letters[i] == '\0') break;  // 相等，跳出后续比较
        if (a.letters[i] == '\0') return true;   // a长度较短，a < b
        if (b.letters[i] == '\0') return false;  // b长度较短，a > b
        if (a.letters[i] != b.letters[i]) return a.letters[i] < b.letters[i];
    }

    // 2. 比较 first（0 < 1）
    if (a.first != b.first) return a.first < b.first;

    // 3. 比较 second（1,2,3,4,0）
    int orderA = (a.second == 0) ? 5 : a.second;
    int orderB = (b.second == 0) ? 5 : b.second;
    if (orderA != orderB) return orderA < orderB;

    // 4. 比较 number（字典序，且短优先）
    if (a.number_len != b.number_len) return a.number_len < b.number_len;
    for (int j = 0; j < a.number_len; j++) {
        if (a.number[j] != b.number[j]) return a.number[j] < b.number[j];
    }
    return false;  // 全相等
}

int main() {
    struct Record records[2005]; // 最多 2001 行
    int recordCount = 0;
    int linenumber = 0;

    char line[100];  // 足够容纳一行

    while (fgets(line, sizeof(line), stdin)) {
        linenumber++;
        // 去除换行符
        int len = my_lenstr(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        // 检查是否为结束行 "~"
        if (my_cmpstr(line, "~") == 0) {
            break;
        }

        char *p = line;

        // 1. 读取 letters
        int idx = 0;
        while (*p && *p != ' ' && idx < 6) {
            records[recordCount].letters[idx++] = *p++;
        }
        records[recordCount].letters[idx] = '\0';

        while (*p == ' ') p++;

        // 2. 读取 first 
        int firstVal = 0;
        while (*p >= '0' && *p <= '9') {
            firstVal = firstVal * 10 + (*p - '0');
            p++;
        }
        records[recordCount].first = firstVal;

        while (*p == ' ') p++;

        // 3. 读取 second
        int secondVal = 0;
        while (*p >= '0' && *p <= '9') {
            secondVal = secondVal * 10 + (*p - '0');
            p++;
        }
        records[recordCount].second = secondVal;

        while (*p == ' ') p++;

        // 4. 读取剩余的数字序列
        idx = 0;
        while (*p && idx < 30) {
            records[recordCount].number[idx++] = *p++;
        }
        records[recordCount].number[idx] = '\0';
        records[recordCount].number_len = idx;

        recordCount++;
    }

    //交换排序
    for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1 - i; j++) {
        if (!Sort(records[j], records[j + 1])) {
            struct Record temp = records[j];
            records[j] = records[j + 1];
            records[j + 1] = temp;
            }
        }
    }
    
    //打印结果
    for (int i = 0; i < recordCount; i++) {
    printf("%s %d %d %s\n", records[i].letters, records[i].first,
           records[i].second, records[i].number);
    }

    return 0;
}