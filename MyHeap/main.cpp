#include <iostream>
#include <vector>

class MyHeap{
    public:
    int size = 0;
    std::vector<int> heap;
    
    //上调
    void SiftUp(int i) {
        int node = heap[i];
        while (i > 0 && node < heap[(i - 1) / 2]) {
            heap[i] = heap[(i - 1) / 2];
            i = (i - 1) / 2;
        }
        heap[i] = node;
    }

    //下调
    void SiftDown(int i) {
        int n = size;
        int node = heap[i];
        while (true) {
            int j = 2 * i + 1;
            if (j >= n) {
                break;
            }
            if (j + 1 < n && heap[j + 1] < heap[j]) {
                j = j + 1;
            }
            if (heap[j] < node) {
                heap[i] = heap[j];
                i = j;
            }
            else{
                break;
            }
        }
        heap[i] = node;


    }

    //插入
    void Insert(int x) {
        heap.push_back(x);
        SiftUp(size);
        ++size; 
    }

    //删除
    int Extract() {
        if (size == 0) {
            return -10086;
        }
        int x = heap[0];
        --size;
        if (size > 0) {
            heap[0] = heap[size];
            SiftDown(0);
        }
        heap.pop_back(); 
        return x;
    }

    //快速建堆
    void Heapify(std::vector<int> value) {
        heap = value;
        size = value.size();
        for (int i = (size - 2) / 2; i >= 0; i--){
            SiftDown(i);
        }
        }

    //清空
    void clear() {
        heap.clear();
        size = 0;
    }

    //堆排序
    std::vector<int> Heapsort() {
        std::vector<int> heap_copy = heap;  
        int n = size;
        for (int i = n - 1; i >= 1; --i) {
            int x = heap[i];
            heap[i] = heap[0];
            heap[0] = x;
            --size;                        
            SiftDown(0);                   
        }
        size = n;                          
        std::vector<int> result = heap;    
        heap = heap_copy;              
        return result;
    }


};

void create_vector(int t, MyHeap& heap) {
    std::vector<int> vec;
    int num;
    for(int i = 0; i < t; i ++){
        std::cin >> num;
        vec.push_back(num);
    }
    heap.Heapify(vec);
}

int main() {
    int times = 0;
    int type = 0;
    MyHeap heap;
    std::cin >> times;
    for(int i = 0; i < times; i ++) {
        std::cin >> type;
        if(type == 1){
            int num = 0;
            std::cin >> num;
            create_vector(num, heap);
        }
        else if(type == 2){
            std::vector<int> res = heap.Heapsort();
            while (!res.empty()){
                int x = res.back();
                res.pop_back();
                std::cout << x << " ";
            }
            std::cout << std::endl;
        }
        else if(type == 3){
            int x = 0;
            std::cin >> x;
            heap.Insert(x);
        }
        else{
            int x = heap.Extract();
            std::cout << x << std::endl;
        }
    }
}