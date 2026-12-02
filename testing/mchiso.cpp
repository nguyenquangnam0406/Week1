#include <iostream>
using namespace std;

const int N = 100005;
int key[N], L[N], R[N], cnt = 0;

// SỬA: thêm ngăn xếp chứa các chỉ số ô đã được giải phóng
int freeList[N], fTop = 0;           // fTop = số ô trống đang chờ tái sử dụng

// SỬA: thêm hàm "xin ô", thay cho "n = ++cnt; key[n] = k;" ở bản trước (giống "new")
int newNode(int k) {
    int i = fTop ? freeList[--fTop]  // còn ô trống thì lấy lại ô cũ
                 : ++cnt;            // hết ô trống mới dùng ô mới
    key[i] = k;
    L[i] = R[i] = 0;                 // QUAN TRỌNG: xóa con cũ, ô tái sử dụng còn dữ liệu của nút trước
    return i;
}

// SỬA: thêm hàm "trả ô", thay cho "delete" ở Code A
void freeNode(int i) {
    freeList[fTop++] = i;
}

void insert(int& n, int k) {
    if (!n) n = newNode(k);          // SỬA: "n = ++cnt; key[n] = k;" -> "n = newNode(k)"
    else if (k < key[n]) insert(L[n], k);
    else if (k > key[n]) insert(R[n], k);
}

int search(int n, int k) {
    if (!n || key[n] == k) return n;
    return search(k < key[n] ? L[n] : R[n], k);
}

void remove(int& n, int k) {
    if (!n) return;
    if (k < key[n])      remove(L[n], k);
    else if (k > key[n]) remove(R[n], k);
    else if (!L[n]) {                // SỬA: thêm { } vì giờ có nhiều lệnh
        int t = n;                   // SỬA: giữ chỉ số nút cũ lại
        n = R[n];                    //      đổi con trỏ cha trước
        freeNode(t);                 //      rồi mới trả ô (giống thứ tự "delete" đã nói ở trên)
    }
    else if (!R[n]) {
        int t = n;                   // SỬA: tương tự nhánh trên
        n = L[n];
        freeNode(t);
    }
    else {
        int s = R[n];
        while (L[s]) s = L[s];
        key[n] = key[s];
        remove(R[n], key[s]);        // KHÔNG đổi: nút s sẽ tự được trả ô khi đệ quy rơi vào nhánh "!L[n]"
    }
}

void inorder(int n) {
    if (!n) return;
    inorder(L[n]);
    cout << key[n] << " ";
    inorder(R[n]);
}

int main() {
    int root = 0;
    for (int x : {5, 3, 8, 1, 4}) insert(root, x);
    inorder(root); cout << "\n";     // 1 3 4 5 8
    remove(root, 3);
    inorder(root); cout << "\n";     // 1 4 5 8
    insert(root, 7);                 // SỬA: thêm để thấy ô trống được dùng lại
    inorder(root); cout << "\n";     // 1 4 5 7 8
    cout << "cnt = " << cnt;         // 5: không tăng, nút 7 dùng lại ô của nút đã xóa
}
