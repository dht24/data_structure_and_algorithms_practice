#include <list>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <sstream>

class Candy {
private:
    std::list<int> my_list;
    std::ostringstream output;

public:
    // 1. 向特定编号元素后插入元素
    void insertAt(int num, int value) {
        if (num != 0) {
        auto it = std::find(my_list.begin(), my_list.end(), num);
        std::advance(it, 1);
        my_list.insert(it, value);
        }

        else {
            my_list.push_front(value);
        }
    }

    // 2. 删除特定编号元素
    void eraseAt(int num) {
        auto it = std::find(my_list.begin(), my_list.end(), num);
        my_list.erase(it);
    }

    // 3. 查找给定编号的元素
    void findValue(int value) {
        if(std::find(my_list.begin(), my_list.end(), value) == my_list.end()){
            output << 0 << " ";
        }
        else{
            output << 1 << " ";
        }
        output << std::endl;
    }

    // 4. 获取元素总个数
    void size() {
        output << my_list.size() << " ";
        output << std::endl;
    }

    // 5. 按顺序输出所有元素
    void printAll() {
        for (const int& value : my_list) {
            output << value << " ";
        }
        output << std::endl;

    }

    // 6. 访问特定编号元素右边的元素
    void checkValue(int value) {
        if (value == 0){
            output << my_list.front() << " ";
        }
        else {
            auto it = std::find(my_list.begin(), my_list.end(), value);
            if(it == -- my_list.end()) {
                output << 0 << " ";
            }
            else {
                output << *(++ it) << " ";
            }
            }
        output << std::endl;
    }

    // 7. 清空
    void clear() {
        my_list.clear();
    }

    // 8. 翻转所有元素顺序
    void reverse() {
        my_list.reverse();
    }

    // 9. 输出流内容
    void flush() {
        std::cout << output.str();
        output.str(""); 
    }
};

void task_type(Candy& candy, int times){
    int type = 0;
    int x = 0;
    int y = 0;
    for (int i = 0; i < times; i ++) {
        std::cin >> type;
        switch (type){
            case 1:
                std::cin >> x >> y;
                candy.insertAt(y , x);
                break;
            case 2:
                std::cin >> x;
                candy.eraseAt(x);
                break;
            case 3:
                std::cin >> x;
                candy.findValue(x);
                break;
            case 4:
                candy.size();
                break;
            case 5:
                candy.printAll();
                break;
            case 6:
                std::cin >> x;
                candy.checkValue(x);
                break;
            case 7:
                candy.clear();
                break;
            case 8:
                candy.reverse();
                break;
        }
    }
    candy.flush();
}

int main(){
    Candy candy;
    int times;
    std::cin >> times;
    task_type(candy, times);
    return 0;

}