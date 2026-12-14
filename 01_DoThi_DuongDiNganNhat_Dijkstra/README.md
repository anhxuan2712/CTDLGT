# Dạng 01: Đồ thị có trọng số — Tìm đường đi ngắn nhất (Dijkstra)

- **File đề thi đã tách:** [DeThi_01-15_Dijkstra.pdf](./DeThi_01-15_Dijkstra.pdf) (15 đề: Đề 01 → Đề 15).
- **Dữ liệu mẫu Đề 01:** [Grap.txt](./Grap.txt).

---

## 1. Đặc điểm chung của cả 15 đề

Tất cả 15 đề đều là **đồ thị vô hướng có trọng số dương** với đúng 5 câu:
- **Câu 1 (2.0 điểm):** Biểu diễn đồ thị G dưới dạng **ma trận trọng số** và lưu vào file `Grap.txt`.
- **Câu 2 (3.0 điểm):** Cài đặt hàm `Nhap` đọc đồ thị từ file `Grap.txt`, lưu vào ma trận `A`.
- **Câu 3 (1.5 điểm):** Cài đặt hàm `HienThi` in đồ thị vừa nhập ra màn hình.
- **Câu 4 (2.0 điểm):** Cài đặt hàm `TimDuongDi` ngắn nhất từ đỉnh bắt đầu `u` đến đỉnh kết thúc `v` bất kỳ.
- **Câu 5 (1.5 điểm):** Cài đặt hàm `main()` gọi `Nhap`, `HienThi`, và `TimDuongDi` theo cặp đỉnh đề cho.

### Danh sách 15 đề trong nhóm

| Đề | Tập đỉnh trên hình | Số đỉnh | Đường đi yêu cầu ở Câu 5 | Lưu ý |
| :-: | :--- | :-: | :---: | :--- |
| **01** | A, B, C, D, E, F | 6 | `A -> E` | Dùng làm mẫu `Grap.txt` trong thư mục này |
| **02** | V1..V6 | 6 | `V1 -> V6` | |
| **03** | V1..V7 | 7 | `V1 -> V7` | |
| **04** | V1..V6 | 6 | `V1 -> V6` | |
| **05** | V1..V6 | 6 | `V1 -> V6` | |
| **06** | V1..V6 | 6 | `V1 -> V6` | Có cạnh cong `V2 - V6` (trọng số 15) |
| **07** | V1..V6 | 6 | `V1 -> V6` | |
| **08** | V1..V6 | 6 | `V1 -> V5` | |
| **09** | X1..X6 | 6 | `X4 -> X5` | |
| **10** | X1..X6 | 6 | `X4 -> X5` | |
| **11** | A, B, C, D, E, F, G, H | 8 | `X4 -> X5` (*) | *Lỗi in đề: hình là A..H nhưng Câu 5 ghi X4→X5 — hỏi giám thị khi thi* |
| **12** | A, B, C, D, E, G, H | 7 | `A -> H` | **Chú ý:** Không có đỉnh `F` |
| **13** | A, B, C, D, E, G, H | 7 | `A -> D` | **Chú ý:** Không có đỉnh `F` |
| **14** | A, B, C, D, E, G, H | 7 | `C -> D` | **Chú ý:** Không có đỉnh `F` |
| **15** | A, B, C, D, E, G, H | 7 | `A -> H` | **Chú ý:** Không có đỉnh `F` |

---

## 2. Hướng dẫn cách làm từng câu

### Bước 1 — Tạo file `Grap.txt` (Câu 1 — 2 điểm)
1. Đặt file `Grap.txt` **cùng thư mục** với file `.cpp` (và file `.exe`).
2. Dòng đầu ghi số đỉnh `n`.
3. `n` dòng tiếp theo ghi ma trận `n × n`:
   - `A[i][j] = w` nếu có cạnh nối đỉnh `i` và `j` với trọng số `w`.
   - `A[i][j] = 0` nếu `i == j` hoặc **không có cạnh nối**.
   - **Kiểm tra đối xứng:** Vì đồ thị vô hướng nên bắt buộc `A[i][j] == A[j][i]`. Hãy kiểm tra lại tổng số ô khác `0` phải bằng `2 × số cạnh trên hình`.

Ví dụ `Grap.txt` của **Đề 01** (6 đỉnh `A, B, C, D, E, F`; 8 cạnh: `A-B:13`, `A-C:14`, `A-D:6`, `B-C:4`, `B-E:9`, `C-E:2`, `C-F:3`, `D-F:5`):

```text
6
0 13 14 6 0 0
13 0 4 0 9 0
14 4 0 0 2 3
6 0 0 0 0 5
0 9 2 0 0 0
0 0 3 5 0 0
```

### Bước 2 — Hàm `Nhap` & `HienThi` (Câu 2 + 3 — 4.5 điểm)
- Dùng `ifstream f("Grap.txt");` kiểm tra `if (!f.is_open())` để tránh lỗi mở nhầm tên file (`Grap.txt` không có chữ `h` ở cuối theo đúng đề!).
- Đọc `n` rồi dùng 2 vòng `for` đọc `A[i][j]`.
- Hàm `HienThi` dùng `setw(5)` (thư viện `<iomanip>`) để căn cột đẹp.

### Bước 3 — Thuật toán Dijkstra + Truy vết (Câu 4 — 2 điểm)
Ý tưởng cực gọn (3 mảng kích thước `MAX`):
- `dist[i]`: khoảng cách ngắn nhất hiện tại từ `u` đến `i` (khởi tạo `INF`, riêng `dist[u] = 0`).
- `daChot[i]`: đánh dấu đỉnh `i` đã cố định khoảng cách ngắn nhất chưa (`false`).
- `truoc[i]`: lưu đỉnh đứng ngay trước `i` trên đường đi ngắn nhất (khởi tạo `-1`) để truy vết ngược từ `v` về `u`.

Lặp tối đa `n` lần:
1. Tìm đỉnh `k` chưa chốt có `dist[k]` nhỏ nhất. Nếu không có (`k == -1`) thì dừng.
2. Đánh dấu `daChot[k] = true`.
3. Với mọi đỉnh `j` chưa chốt và có cạnh nối (`A[k][j] > 0`): nếu `dist[k] + A[k][j] < dist[j]` thì cập nhật `dist[j] = dist[k] + A[k][j]` và `truoc[j] = k`.
4. Sau vòng lặp: nếu `dist[v] == INF` thì không có đường đi; ngược lại truy ngược mảng `truoc` từ `v` về `u` vào mảng `path[]` rồi in ngược từ cuối mảng về đầu.

---

## 3. Mẫu code C++ đầy đủ

```cpp
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX = 100;
const int INF = 1000000000;

string tenDinh[MAX] = {"A", "B", "C", "D", "E", "F"};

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
    cout << "So dinh: " << n << "\nMa tran trong so:\n";
    cout << setw(5) << " ";
    for (int j = 0; j < n; j++) cout << setw(5) << tenDinh[j];
    cout << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(5) << tenDinh[i];
        for (int j = 0; j < n; j++) cout << setw(5) << A[i][j];
        cout << "\n";
    }
}

void TimDuongDi(int A[MAX][MAX], int n, int u, int v) {
    int dist[MAX], truoc[MAX];
    bool daChot[MAX];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        truoc[i] = -1;
        daChot[i] = false;
    }
    dist[u] = 0;

    for (int buoc = 0; buoc < n; buoc++) {
        int k = -1, minDist = INF;
        for (int i = 0; i < n; i++) {
            if (!daChot[i] && dist[i] < minDist) {
                minDist = dist[i];
                k = i;
            }
        }
        if (k == -1) break;
        daChot[k] = true;
        if (k == v) break;

        for (int j = 0; j < n; j++) {
            if (!daChot[j] && A[k][j] > 0 && dist[k] + A[k][j] < dist[j]) {
                dist[j] = dist[k] + A[k][j];
                truoc[j] = k;
            }
        }
    }

    if (dist[v] == INF) {
        cout << "Khong co duong di tu " << tenDinh[u] << " den " << tenDinh[v] << ".\n";
        return;
    }

    int path[MAX], len = 0;
    for (int cur = v; cur != -1; cur = truoc[cur]) path[len++] = cur;

    cout << "Duong di ngan nhat tu " << tenDinh[u] << " den " << tenDinh[v] << ": ";
    for (int i = len - 1; i >= 0; i--) {
        cout << tenDinh[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\nTong do dai: " << dist[v] << "\n";
}

int main() {
    int A[MAX][MAX], n = 0;
    if (!Nhap(A, n, "Grap.txt")) return 1;
    HienThi(A, n);
    cout << "\n";
    TimDuongDi(A, n, 0, 4); // De 01: A (0) -> E (4)
    return 0;
}
```
