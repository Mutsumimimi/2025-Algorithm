#include <iostream>
#include <vector>
#include <cmath>
#include <cstdint>

#define DTYPE int32_t

class Node {
    public:
        Node *parent = nullptr;       // 父节点
        std::vector<Node *> child;  // 儿子
        DTYPE value;        // 节点自己的值
        DTYPE sum_value = 0;   // 以节点为根的子树的值的和

        Node(DTYPE val){ value = val; };
        void printinfo();
};

void Node::printinfo(){
    // 调试
    std::cout << "Node value = " << value << std::endl;
}

class Tree {
    public:
        std::vector<Node> list;

        void add_node(DTYPE val);
        void add_relation(int p, int c);
        Node *get_root();   // 获取根节点，假设 list 中每个节点都在树上
        DTYPE get_subtree(Node *node);
        DTYPE get_max_subtree(Node *node);    // 找到和最大的子树
};

void Tree::add_node(DTYPE val) {
    Node newnode(val);
    list.push_back(newnode);    // 向list添加新节点
}

void Tree::add_relation(int p, int c) {
    list[p-1].child.push_back(&list[c-1]);  // 为父节点添加一个孩子
    list[c-1].parent = &list[p-1];  // 孩子节点添加父亲
}

Node *Tree::get_root(){
    Node *node = &list[0]; 
    while (node->parent != nullptr) {
        node = node->parent;
    }
    return node;
}

DTYPE Tree::get_subtree(Node *node) {
    DTYPE sum = node->value;
    if (node->child.size() != 0){
        for (Node *child : node->child) {
            sum += Tree::get_max_subtree(child);
        }
    }
    node->sum_value = sum;  // 更新 node 的子树和
    return sum;
}

DTYPE Tree::get_max_subtree(Node *node) {
    DTYPE max = node->sum_value;
    if (node->child.size() != 0){
        for (Node *child : node->child) {
            max = std::max(max, Tree::get_max_subtree(child));  // 在子节点的sum_value和当下的max做比较
        }
    }
    return max;
}

int main() {

    int N;  // 节点数
    std::cin >> N;
    std::vector<DTYPE> arr(N);  // 储存N个节点的 value
    for (int i = 0; i < N; ++i) {
        std::cin >> arr[i];
    }

    int relation[N-1][2];
    for (int i = 0; i < N-1; ++i) {
        // N-1 行输入，表示节点关系
        std::cin >> relation[i][0];
        std::cin >> relation[i][1];  // 父亲，孩子
    }

    Tree tree;
    // 1. 添加 node
    for (int val : arr){
        tree.add_node(val);
    }
    // 2. 添加父子关系
    for (int i = 0; i < N-1; ++i) {
        tree.add_relation(relation[i][0], relation[i][1]);
    }
    // 3. 得到root节点
    Node *root = tree.get_root();
    // 4. get_subtree
    tree.get_subtree(root);
    // 5. get_max
    DTYPE result = tree.get_max_subtree(root);
    std::cout << result;
}