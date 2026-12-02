#include <iostream>
using namespace std;

// SỬA: bỏ L[], R[], cnt, freeList. Vị trí con được tính bằng công thức 2i và 2i+1
const int N = 1 << 20;
int key[N];
bool used[N];                         // SỬA: thay cho "0 = rỗng", đánh dấu ô nào đang có nút

bool has(int i) { return i < N && used[i]; }   // SỬA: thêm hàm kiểm tra "ô i có nút không" (kèm chặn tràn mảng)

// SỬA: bỏ "int& n", i chỉ là vị trí đang xét, gốc luôn là 1 nên không cần trả/gắn lại gì
void insert(int i, int k) {
    if (i >= N) return;               // SỬA: hết chỗ trong mảng thì bỏ qua
    if (!used[i]) { used[i] = true; key[i] = k; }   // SỬA: "n = newNode(k)" -> ghi thẳng vào ô i
    else if (k < key[i]) insert(2 * i, k);          // SỬA: "L[n]" -> "2*i"
    else if (k > key[i]) insert(2 * i + 1, k);      // SỬA: "R[n]" -> "2*i+1"
}

int search(int i, int k) {            // trả về vị trí của khóa, 0 nếu không thấy
    if (!has(i)) return 0;
    if (key[i] == k) return i;
    return search(k < key[i] ? 2 * i : 2 * i + 1, k);
}

// SỬA: không còn "nối con lên cha" bằng cách đổi con trỏ, vì vị trí gắn chặt với công thức.
//      Thay bằng: luôn chép khóa của nút thay thế lên i rồi xóa nút thay thế đó (đệ quy)
void remove(int i, int k) {
    if (!has(i)) return;
    if (k < key[i])      remove(2 * i, k);
    else if (k > key[i]) remove(2 * i + 1, k);
    else if (has(2 * i + 1)) {        // có con phải: thay bằng nút nhỏ nhất bên phải (như cũ)
        int s = 2 * i + 1;
        while (has(2 * s)) s = 2 * s;
        key[i] = key[s];
        remove(2 * i + 1, key[s]);
    }
    else if (has(2 * i)) {            // SỬA: chỉ có con trái: thay bằng nút lớn nhất bên trái
        int s = 2 * i;                //      (không thể "nối cây con lên" như bản con trỏ)
        while (has(2 * s + 1)) s = 2 * s + 1;
        key[i] = key[s];
        remove(2 * i, key[s]);
    }
    else used[i] = false;             // SỬA: nút lá: chỉ cần đánh dấu ô trống, thay cho "freeNode"
}

void inorder(int i) {
    if (!has(i)) return;
    inorder(2 * i);
    cout << key[i] << " ";
    inorder(2 * i + 1);
}

int main() {
    for (int x : {5, 3, 8, 1, 4}) insert(1, x);   // SỬA: "insert(root, x)" -> "insert(1, x)"
    inorder(1); cout << "\n";                      // 1 3 4 5 8
    remove(1, 3);
    inorder(1); cout << "\n";                      // 1 4 5 8
    insert(1, 7);
    inorder(1);                                    // 1 4 5 7 8
}
