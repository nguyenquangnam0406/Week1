#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
};

// SỬA: "Node* insert(Node* n, int k)" -> "void insert(Node*& n, int k)"
//      n là tham chiếu tới con trỏ, nên gán n = ... là sửa trực tiếp con trỏ bên ngoài
//      (root, hoặc left/right của nút cha), không cần trả kết quả về rồi gắn lại
void insert(Node*& n, int k) {
    if (!n) n = new Node{k};                  // SỬA: "return new Node{k}" -> "n = new Node{k}"
    else if (k < n->key) insert(n->left, k);  // SỬA: bỏ "n->left = ..." vì không cần gắn lại
    else if (k > n->key) insert(n->right, k); // SỬA: bỏ "n->right = ..."
    // SỬA: bỏ "return n;"
}

Node* search(Node* n, int k) {                // giữ nguyên
    if (!n || n->key == k) return n;
    return search(k < n->key ? n->left : n->right, k);
}

// SỬA: "Node* remove(Node* n, int k)" -> "void remove(Node*& n, int k)"
void remove(Node*& n, int k) {
    if (!n) return;                           // SỬA: "return nullptr" -> "return" (hàm void)
    if (k < n->key)      remove(n->left, k);  // SỬA: bỏ "n->left = ..."
    else if (k > n->key) remove(n->right, k); // SỬA: bỏ "n->right = ..."
    else if (!n->left)   n = n->right;        // SỬA: "return n->right" -> "n = n->right"
    else if (!n->right)  n = n->left;         // SỬA: "return n->left"  -> "n = n->left"
    else {
        Node* s = n->right;
        while (s->left) s = s->left;
        n->key = s->key;
        remove(n->right, s->key);             // SỬA: bỏ "n->right = ..."
    }
    // SỬA: bỏ "return n;"
}

void inorder(Node* n) {                       // giữ nguyên
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

int main() {
    Node* root = nullptr;
    for (int x : {5, 3, 8, 1, 4}) insert(root, x);  // SỬA: "root = insert(root, x)" -> "insert(root, x)"
    inorder(root);                                  // 1 3 4 5 8
    cout << "\n";
    remove(root, 3);                                // SỬA: "root = remove(root, 3)" -> "remove(root, 3)"
    inorder(root);                                  // 1 4 5 8
}
