#include <iostream>
#include <string>

struct Node {
    char self;
    Node* left;
    Node* right;
};

Node* BuildTree(std::string &preorder, int &index) {
    if (index >= preorder.size() || preorder[index] == '#') {
        index++; 
        return nullptr;
    }
    Node* node = new Node;
    (*node).self = preorder[index]; 
    index++;
    (*node).left = BuildTree(preorder, index);
    (*node).right = BuildTree(preorder, index);
    return node;
}

void TraverseInorder(Node* root, std::string& result) {
    if (!root) {
        return;
    }
    TraverseInorder((*root).left, result);
    result.push_back((*root).self);
    TraverseInorder((*root).right, result);
}

int main() {
    std::string preorder;
    int index = 0;
    std::getline(std::cin, preorder);
    Node* root = BuildTree(preorder, index);
    std::string result;
    TraverseInorder(root, result);
    std::cout << result << std::endl;
    return 0;
}