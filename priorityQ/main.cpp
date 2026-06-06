#include <iostream>
#include <queue>
#include <vector>
#include <map>

//一个结构体，存储放入袋子中糖的编号与甜度
struct Candy {
    long long sweet;
    long long id;
};

//重定义优先级队列比较器
struct CandyCompare {

    //重载()运算符，以修改优先级队列内部的comp(a, b)

    bool operator () (const Candy& a, const Candy& b){
        if(a.sweet != b.sweet){

            return a.sweet < b.sweet;  //优先判断甜度大小

        }

        return a.id > b.id;  //甜度相同时再判断编号

    }
};


int main() {
    int times = 0; //操作次数
    std::cin >> times;
    int type = 0; //操作类型
    int id = 1; //糖果编号
    std::priority_queue<Candy, std::vector<Candy>, CandyCompare> candy;
    std::map<int, int> new_sweet;  //记录糖果最新甜度
    for (int i = 0; i < times; i ++){

        std::cin >> type;
        if( type == 1 ){  //操作类型1:放入新糖果
            
            int x;
            std::cin >> x;
            candy.push({x, id});
            new_sweet[id] = x;
            id ++;

        }
        else if( type == 2 ){  //操作类型2
            while( !candy.empty() && new_sweet[candy.top().id] != candy.top().sweet ){
                //先删除队首未更新甜度的糖果
                candy.pop();
            }
            //删除队首糖果
            if( !candy.empty() ){
                candy.pop();
            }
        }
        else{  //操作类型3
            int i, x;
            std::cin >> i >> x;

            //判断是否为已经购买的糖果
            if( new_sweet.count(i) ){

                //将糖果最新甜度信息记录在info中
                new_sweet[i] = x;
                //推入一个新状态的糖果
                candy.push({x, i});

            }
            
        }

        //操作结束，开始返回最美味糖的美味度
        while( !candy.empty() && new_sweet[candy.top().id] != candy.top().sweet ){
            //先清除队首所有过期数据(不在袋中或甜度不等于最新甜度)
            candy.pop();

        }

        if( candy.empty() ){
            std::cout << -1 << std::endl;
        }
        else{
            std::cout << candy.top().sweet << std::endl;
        }
        

    }
    return 0;
}
