#include <iostream>
#include <stack>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
};

Node** find(Node*& root, int k) {    // giữ nguyên bản D
    Node** p = &root;
    while (*p && (*p)->key != k)
        p = k < (*p)->key ? &(*p)->left : &(*p)->right;
    return p;
}

void insert(Node*& root, int k) {    // giữ nguyên bản D
    Node** p = find(root, k);
    if (!*p) *p = new Node{k};
}

Node* search(Node* root, int k) {    // giữ nguyên bản D
    return *find(root, k);
}

void remove(Node*& root, int k) {
    Node** p = find(root, k);
    Node* t = *p;
    if (!t) return;
    if (!t->left) {                  // SỬA: thêm { } vì giờ có 2 lệnh
        *p = t->right;               //      đổi ô con trỏ của cha trước
        delete t;                    // SỬA: thêm delete, sau khi đã đổi con trỏ
    }
    else if (!t->right) {
        *p = t->left;                // SỬA: tương tự nhánh trên
        delete t;
    }
    else {
        Node** q = &t->right;
        while ((*q)->left) q = &(*q)->left;
        Node* s = *q;                // SỬA: giữ nút kế nhiệm lại ("s"), vì nút bị xóa là s chứ không phải t
        t->key = s->key;
        *q = s->right;               // nối con phải của s lên ô cha của s
        delete s;                    // SỬA: thêm delete s (sau khi đã nối xong, không đọc s nữa)
    }
}

// SỬA: thêm clear dạng vòng lặp (giữ đúng tinh thần D, không đệ quy)
void clear(Node*& root) {
    stack<Node*> st;
    if (root) st.push(root);
    while (!st.empty()) {
        Node* n = st.top(); st.pop();
        if (n->left)  st.push(n->left);    // cất hai con vào ngăn xếp TRƯỚC khi xóa n,
        if (n->right) st.push(n->right);   // nếu xóa n trước thì mất đường tới con
        delete n;
    }
    root = nullptr;
}

void inorder(Node* n) {              // giữ nguyên bản D
    stack<Node*> st;
    while (n || !st.empty()) {
        while (n) { st.push(n); n = n->left; }
        n = st.top(); st.pop();
        cout << n->key << " ";
        n = n->right;
    }
}

int main() {
    Node* root = nullptr;
    for (int x : {5, 3, 8, 1, 4}) insert(root, x);
    inorder(root); cout << "\n";      // 1 3 4 5 8
    remove(root, 3);
    inorder(root); cout << "\n";      // 1 4 5 8
    clear(root);                      // SỬA: thêm, dọn sạch trước khi thoát
}
