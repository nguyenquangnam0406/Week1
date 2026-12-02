#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
};

void insert(Node*& n, int k) {               // giữ nguyên Code A
    if (!n) n = new Node{k};                 // "new" tương đương newNode() ở B
    else if (k < n->key) insert(n->left, k);
    else if (k > n->key) insert(n->right, k);
}

Node* search(Node* n, int k) {               // giữ nguyên Code A
    if (!n || n->key == k) return n;
    return search(k < n->key ? n->left : n->right, k);
}

void remove(Node*& n, int k) {
    if (!n) return;
    if (k < n->key)      remove(n->left, k);
    else if (k > n->key) remove(n->right, k);
    else if (!n->left) {                     // SỬA: thêm { } vì giờ có nhiều lệnh
        Node* t = n;                         // SỬA: giữ nút cũ lại (như "int t = n" ở B)
        n = n->right;                        //      đổi con trỏ cha trước
        delete t;                            // SỬA: thêm delete, tương đương freeNode(t) ở B
    }
    else if (!n->right) {
        Node* t = n;                         // SỬA: tương tự nhánh trên
        n = n->left;
        delete t;
    }
    else {
        Node* s = n->right;
        while (s->left) s = s->left;
        n->key = s->key;
        remove(n->right, s->key);            // KHÔNG đổi: nút s sẽ tự bị delete khi đệ quy rơi vào nhánh "!n->left"
    }
}

// SỬA: thêm hàm xóa toàn bộ cây, để giải phóng hết nút còn lại khi kết thúc chương trình
//      (B không cần vì mảng toàn cục tự giải phóng khi chương trình thoát)
void clear(Node*& n) {
    if (!n) return;
    clear(n->left);                          // xóa cây con trước (hậu thứ tự):
    clear(n->right);                         // xóa nút cha trước thì mất đường tới con
    delete n;
    n = nullptr;
}

void inorder(Node* n) {                      // giữ nguyên Code A
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

int main() {
    Node* root = nullptr;
    for (int x : {5, 3, 8, 1, 4}) insert(root, x);
    inorder(root); cout << "\n";             // 1 3 4 5 8
    remove(root, 3);
    inorder(root); cout << "\n";             // 1 4 5 8
    insert(root, 7);                         // nút mới có thể dùng lại vùng nhớ vừa delete
    inorder(root); cout << "\n";             // 1 4 5 7 8
    clear(root);                             // SỬA: thêm, dọn sạch trước khi thoát
}
