#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
    // SỬA: bỏ constructor Node(int k) : key(k), left(nullptr), right(nullptr) {}
    //      thay bằng giá trị mặc định "= nullptr" ngay tại khai báo
    // SỬA: khai báo 2 con trỏ trên cùng 1 dòng cho gọn
};

Node* insert(Node* n, int k) {          // SỬA: đổi tên tham số node -> n, key -> k cho ngắn
    if (!n) return new Node{k};         // SỬA: "node == nullptr" -> "!n"; "new Node(key)" -> "new Node{k}"
    if (k < n->key)      n->left  = insert(n->left, k);    // SỬA: gộp mỗi nhánh vào 1 dòng
    else if (k > n->key) n->right = insert(n->right, k);   //      (bỏ xuống dòng, logic không đổi)
    return n;
}

Node* search(Node* n, int k) {
    if (!n || n->key == k) return n;
    return search(k < n->key ? n->left : n->right, k);
    // SỬA: gộp 2 dòng "if (key < ...) return search(left); return search(right);"
    //      thành 1 dòng dùng toán tử ? :
}

// SỬA: bỏ hẳn hàm minNode(), vì chỉ dùng 1 chỗ nên viết thẳng vòng while trong remove()

Node* remove(Node* n, int k) {
    if (!n) return nullptr;
    if (k < n->key)      n->left  = remove(n->left, k);
    else if (k > n->key) n->right = remove(n->right, k);
    else if (!n->left)   return n->right;   // SỬA: gộp vào chuỗi else if (bản gốc nằm trong khối else { })
                                            // SỬA: bỏ "Node* r = node->right; delete node;"
                                            //      -> return thẳng n->right (nút cũ không được giải phóng, rò rỉ bộ nhớ)
    else if (!n->right)  return n->left;    // SỬA: tương tự, bỏ "Node* l" và "delete node"
    else {                                  // trường hợp 2 con
        Node* s = n->right;                 // SỬA: bản gốc gọi minNode(node->right),
        while (s->left) s = s->left;        //      giờ viết thẳng vòng lặp tìm nút nhỏ nhất bên phải
        n->key = s->key;                    // chép khóa của nút kế nhiệm lên nút cần xóa (giữ nguyên)
        n->right = remove(n->right, s->key);// xóa nút kế nhiệm ở cây con phải (giữ nguyên)
    }
    return n;
}

void inorder(Node* n) {
    if (!n) return;                         // SỬA: đổi "if (node) { ... }" thành "thoát sớm nếu rỗng"
    inorder(n->left);                       //      để bớt một cấp thụt lề, kết quả giống hệt
    cout << n->key << " ";
    inorder(n->right);
}

int main() {
    Node* root = nullptr;
    for (int x : {5, 3, 8, 1, 4}) root = insert(root, x);
    inorder(root);                          // 1 3 4 5 8
    cout << "\n";                           // (giữ như bản gốc để xuống dòng giữa hai lần in)
    root = remove(root, 3);
    inorder(root);                          // 1 4 5 8
}
