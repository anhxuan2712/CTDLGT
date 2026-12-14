# Dạng 03: Đồ thị không trọng số — Tìm đường đi theo chiều sâu (DFS)

- **File đề thi đã tách:** [DeThi_BoSung_06-10_DFS.pdf](./DeThi_BoSung_06-10_DFS.pdf) (5 đề: Bổ sung 6 → Bổ sung 10).
- **Dữ liệu mẫu Bổ sung 6:** [Grap.txt](./Grap.txt).

---

## 1. Đặc điểm chung của cả 5 đề

Cấu trúc giống hệt Dạng 02 (BFS), chỉ thay Câu 4 từ tìm kiếm theo chiều rộng sang **tìm kiếm theo chiều sâu (DFS)**:
- **Câu 1 (2.0 điểm):** Biểu diễn đồ thị G dưới dạng **ma trận kề** (0/1) và lưu vào file `Grap.txt`.
- **Câu 2 (3.0 điểm):** Cài đặt hàm `Nhap` đọc đồ thị từ `Grap.txt` vào ma trận `A`.
- **Câu 3 (1.5 điểm):** Cài đặt hàm `HienThi` in ma trận ra màn hình.
- **Câu 4 (2.0 điểm):** Áp dụng chiến lược **tìm kiếm theo chiều sâu (DFS)**, cài đặt hàm `TimKiem` tìm đường đi từ `u` đến `v` bất kỳ.
- **Câu 5 (1.5 điểm):** Cài đặt `main()` gọi `Nhap`, `HienThi`, và tìm đường đi từ **D đến E**.

| Đề | Tập đỉnh | Số đỉnh | Đường đi Câu 5 | Lưu ý |
| :-: | :--- | :-: | :---: | :--- |
| **Bổ sung 6** | A, B, C, D, E, F | 6 | `D -> E` | Dùng làm mẫu `Grap.txt` trong thư mục này |
| **Bổ sung 7** | A, B, C, D, E, F | 6 | `D -> E` | |
| **Bổ sung 8** | A, B, C, D, E, F, G | 7 | `D -> E` | |
| **Bổ sung 9** | A, B, C, D, E, F, G | 7 | `D -> E` | |
| **Bổ sung 10** | A, B, C, D, E, F, G | 7 | `D -> E` | *Đề gốc gõ thiếu: "chiều s," tức là "chiều sâu"* |

---

## 2. Hướng dẫn cách làm từng câu

- **Câu 1, 2, 3 (6.5 điểm):** Làm giống hệt Dạng 02 (tạo `Grap.txt` đối xứng 0/1, đọc file bằng `ifstream`, in ma trận bằng `HienThi`).
- **Câu 4 — DFS đệ quy + Truy vết (2 điểm):**
  1. Khởi tạo `daTham[i] = false`, `truoc[i] = -1`.
  2. Gọi `DFS(A, n, u, v, daTham, truoc)`:
     - Đánh dấu `daTham[cur] = true`.
     - Nếu `cur == v` thì dừng.
     - Duyệt `next` từ `0` đến `n - 1`: nếu `A[cur][next] == 1 && !daTham[next]` thì gán `truoc[next] = cur` rồi gọi đệ quy `DFS(..., next, ...)`.
  3. Sau khi DFS xong: nếu `!daTham[v]` thì không có đường đi; ngược lại truy ngược mảng `truoc[]` từ `v` về `u` để in đường đi.

> **Mẹo so sánh BFS và DFS:**
> - **BFS** dùng `queue` → luôn tìm ra đường đi **ít cạnh nhất** (ví dụ `D -> A -> B -> E`).
> - **DFS** dùng đệ quy (hoặc `stack`) → đi sâu hết một nhánh trước khi quay lui (ví dụ `D -> A -> B -> C -> E`), code rất ngắn chỉ ~10 dòng.

---

## 3. Mẫu code C++ đầy đủ

```cpp
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX = 100;
string tenDinh[MAX] = {"A", "B", "C", "D", "E", "F", "G"};

bool Nhap(int A[MAX][MAX], int &n, const char *filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        cout << "Khong mo duoc file " << filename << "!\n";
        return false;
    }
    f >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            f >> A[i][j];
    f.close();
    return true;
}

void HienThi(int A[MAX][MAX], int n) {
    cout << "So dinh: " << n << "\nMa tran ke:\n";
    cout << setw(4) << " ";
    for (int j = 0; j < n; j++) cout << setw(4) << tenDinh[j];
    cout << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(4) << tenDinh[i];
        for (int j = 0; j < n; j++) cout << setw(4) << A[i][j];
        cout << "\n";
    }
}

void DFS(int A[MAX][MAX], int n, int cur, int v, bool daTham[MAX], int truoc[MAX]) {
    daTham[cur] = true;
    if (cur == v) return;

    for (int next = 0; next < n; next++) {
        if (A[cur][next] == 1 && !daTham[next]) {
            truoc[next] = cur;
            DFS(A, n, next, v, daTham, truoc);
            if (daTham[v]) return;
        }
    }
}

void TimKiem(int A[MAX][MAX], int n, int u, int v) {
    bool daTham[MAX];
    int truoc[MAX];
    for (int i = 0; i < n; i++) {
        daTham[i] = false;
        truoc[i] = -1;
    }

    DFS(A, n, u, v, daTham, truoc);

    if (!daTham[v]) {
        cout << "Khong co duong di tu " << tenDinh[u] << " den " << tenDinh[v] << ".\n";
        return;
    }

    int path[MAX], len = 0;
    for (int cur = v; cur != -1; cur = truoc[cur]) path[len++] = cur;

    cout << "Duong di theo DFS tu " << tenDinh[u] << " den " << tenDinh[v] << ": ";
    for (int i = len - 1; i >= 0; i--) {
        cout << tenDinh[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

int main() {
    int A[MAX][MAX], n = 0;
    if (!Nhap(A, n, "Grap.txt")) return 1;
    HienThi(A, n);
    cout << "\n";
    TimKiem(A, n, 3, 4); // D (3) -> E (4)
    return 0;
}
```
