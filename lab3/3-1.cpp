#include <iostream>
#include <vector>

class Node {
    public:
        int value;
        Node* next;
        Node(){next = nullptr;}
};

int find_min_sum(Node* &list) {
    int minSum = 0;     // 最小的两个数之和
    int minId = 0;      // 索引
    Node* temp = list;
    Node* parent_temp = nullptr;

    // 找到最小和
    for(int i = 0; temp->next != nullptr; i++) {
        int a = temp->value + temp->next->value;
        if (i == 0) {
            minSum = a;
        } else if (a < minSum) {
            minSum = a;
            minId = i;
        }
        temp = temp->next;
    }
    // 指针移动到节点
    temp = list;
    for(int i = 0; i < minId; i++) {
        parent_temp = temp;
        temp = temp->next;
    }
    // 插入新节点
    Node* newNode = new Node();
    newNode->value = minSum;
    newNode->next = temp->next->next;
    if (parent_temp) {
        parent_temp->next = newNode;
    } else {
        // 指向头结点
        list = newNode;
    }
    return minSum;
}

int main(){
    int N;
    std::cin >> N;
    // std::vector<int> list;
    Node* parent = nullptr;
    Node* list = nullptr;
    for(int i = 0; i < N; i++) {
        // std::cin >> list[i];
        Node* p = new Node(); // 构建链表
        std::cin >> p->value;

        if (i == 0) {
            list = p;
        }

        if (parent) {
            parent->next = p;
            parent = p;
        } else {
            parent = p;
        }
    }
    int total_sum = 0;
    for (int i = 0; i < N-1; i++) {
        // 每次合并两个节点成一个新节点
        total_sum += find_min_sum(list);
    }

    std::cout << total_sum;
    // 动态规划
    // dp[i] = dp[i-1] + min(a_i + a_(i+1))
    return 0;
}