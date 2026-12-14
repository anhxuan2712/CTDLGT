# Dạng 02: Đồ thị không trọng số — Tìm đường đi theo chiều rộng (BFS)

- **File đề thi đã tách:** [DeThi_BoSung_01-05_BFS.pdf](./DeThi_BoSung_01-05_BFS.pdf) (5 đề: Bổ sung 1 → Bổ sung 5).
- **Dữ liệu mẫu Bổ sung 1:** [Grap.txt](./Grap.txt).

---

## 1. Đặc điểm chung của cả 5 đề

Cả 5 đề đều là **đồ thị vô hướng không trọng số** với 5 câu:
- **Câu 1 (2.0 điểm):** Biểu diễn đồ thị G dưới dạng **ma trận kề** (0/1) và lưu vào file `Grap.txt`.
- **Câu 2 (3.0 điểm):** Cài đặt hàm `Nhap` đọc đồ thị từ `Grap.txt` vào ma trận `A`.
- **Câu 3 (1.5 điểm):** Cài đặt hàm `HienThi` in ma trận ra màn hình.
- **Câu 4 (2.0 điểm):** Áp dụng chiến lược **tìm kiếm theo chiều rộng (BFS)**, cài đặt hàm `TimKiem` tìm đường đi từ `u` đến `v` bất kỳ.
- **Câu 5 (1.5 điểm):** Cài đặt `main()` gọi `Nhap`, `HienThi`, và tìm đường đi từ **D đến E**.

| Đề | Tập đỉnh | Số đỉnh | Đường đi Câu 5 |
| :-: | :--- | :-: | :---: |
| **Bổ sung 1** | A, B, C, D, E, F | 6 | `D -> E` |
| **Bổ sung 2** | A, B, C, D, E, F | 6 | `D -> E` |
| **Bổ sung 3** | A, B, C, D, E, F, G | 7 | `D -> E` |
| **Bổ sung 4** | A, B, C, D, E, F, G | 7 | `D -> E` |
| **Bổ sung 5** | A, B, C, D, E, F, G | 7 | `D -> E` |

---

## 2. Hướng dẫn cách làm từng câu

### Bước 1 — Tạo file `Grap.txt` (Câu 1 — 2 điểm)
- Dòng đầu ghi số đỉnh `n` (`6` cho Bổ sung 1–2; `7` cho Bổ sung 3–5).
- `n` dòng sau ghi ma trận kề: có cạnh nối ghi `1`, không nối ghi `0`, ma trận đối xứng (`A[i][j] == A[j][i]`), đường chéo chính bằng `0`.

Ví dụ `Grap.txt` của **Bổ sung 1** (6 đỉnh `A..F`, các cạnh: `A-B`, `A-D`, `A-F`, `B-C`, `B-E`, `C-E`, `C-F`, `D-F`):

```text
6
0 1 0 1 0 1
1 0 1 0 1 0
0 1 0 0 1 1
1 0 0 0 0 1
0 1 1 0 0 0
1 0 1 1 0 0
```

### Bước 2 — Hàm `Nhap` và `HienThi` (Câu 2 + 3 — 4.5 điểm)
- Giống hệt Dạng 01 (Dijkstra). Chú ý tên file chính xác là `Grap.txt`.

### Bước 3 — Thuật toán BFS + Truy vết (Câu 4 — 2 điểm)
- Dùng **hàng đợi** `queue<int> q;` (thư viện `<queue>`), mảng `daTham[]` và mảng `truoc[]`.
- Khởi tạo: `daTham[u] = true; q.push(u);`
- Chừng nào hàng đợi chưa rỗng:
  1. Lấy đỉnh đầu hàng đợi `cur = q.front(); q.pop();`.
  2. Nếu `cur == v` thì dừng (đã tới đích).
  3. Duyệt mọi đỉnh `next` từ `0` đến `n - 1`: nếu `A[cur][next] == 1` và `!daTham[next]` thì:
     - **Đánh dấu ngay** `daTham[next] = true;` *(tránh đưa 1 đỉnh vào hàng đợi nhiều lần!)*
     - Lưu vết `truoc[next] = cur;`
     - Đẩy `q.push(next);`
- Sau vòng lặp: kiểm tra `daTham[v]`, truy ngược mảng `truoc` từ `v` về `u` và in đường đi.

---

## 3. Mẫu code C++ đầy đủ

```cpp
#include <iostream>
#include <fstream>
#include <iomanip>
#include <queue>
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

void TimKiem(int A[MAX][MAX], int n, int u, int v) {
    bool daTham[MAX];
    int truoc[MAX];
    for (int i = 0; i < n; i++) {
        daTham[i] = false;
        truoc[i] = -1;
    }

    queue<int> q;
    daTham[u] = true;
    q.push(u);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        if (cur == v) break;

        for (int next = 0; next < n; next++) {
            if (A[cur][next] == 1 && !daTham[next]) {
                daTham[next] = true;
                truoc[next] = cur;
                q.push(next);
            }
        }
    }

    if (!daTham[v]) {
        cout << "Khong co duong di tu " << tenDinh[u] << " den " << tenDinh[v] << ".\n";
        return;
    }

    int path[MAX], len = 0;
    for (int cur = v; cur != -1; cur = truoc[cur]) path[len++] = cur;

    cout << "Duong di theo BFS tu " << tenDinh[u] << " den " << tenDinh[v] << ": ";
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
