# Dạng 06: Mảng số + Kiểm tra tăng dần + Quick Sort + Tìm kiếm nhị phân

- **File đề thi đã tách:** [DeThi_73-75_QuickSort.pdf](./DeThi_73-75_QuickSort.pdf) (3 đề: Đề 73, 74, 75).

---

## 1. Cấu trúc điểm chung của cả 3 đề

| Đề | Kiểu phần tử mảng | Yêu cầu |
| :-: | :--- | :--- |
| **73** | Mảng `n` **số nguyên** (`int`) | Nhập → Xuất → Kiểm tra tăng dần → Quick Sort tăng dần → Tìm kiếm nhị phân `X` |
| **74** | Mảng `n` **số thực** (`float`/`double`) | Giống Đề 73 (chỉ đổi `int` thành `double`/`float`) |
| **75** | Mảng `n` **số thực** (`float`/`double`) | Giống Đề 74 |

Phân bổ điểm:
- **Câu 1 (2.0 điểm):** Viết hàm nhập mảng `n` số.
- **Câu 2 (1.0 điểm):** Viết hàm xuất mảng `n` số.
- **Câu 3 (1.0 điểm):** Viết hàm kiểm tra mảng vừa nhập có đang sắp xếp tăng dần hay không.
- **Câu 4 (3.0 điểm):** Viết hàm **Quick Sort** (chiến lược chia để trị) sắp xếp mảng tăng dần.
- **Câu 5 (1.5 điểm):** Viết hàm **Tìm kiếm nhị phân** tìm **các** phần tử bằng `X`.
- **Câu 6 (1.5 điểm):** Trong `main()`: nhập + xuất → **nếu mảng chưa tăng dần mới gọi Quick Sort** → gọi tìm kiếm hiển thị các phần tử bằng `X`.

---

## 2. Hướng dẫn cách làm từng câu

1. **Hàm `kiemTraTangDan` (Câu 3):**
   - Duyệt `i` từ `0` đến `n - 2`. Chỉ cần gặp 1 cặp `a[i] > a[i + 1]` thì trả về `false` ngay. Qua hết vòng lặp thì trả về `true`.
   - Lưu ý trong `main()` phải có nhánh `if (!kiemTraTangDan(a, n)) quickSort(a, 0, n - 1);` đúng yêu cầu đề (không gọi Quick Sort mù quáng mà không kiểm tra).
2. **Hàm `quickSort` (Câu 4 — 3 điểm):**
   - Chọn chốt ở giữa `pivot = a[(left + right) / 2]`.
   - Cho `i` chạy từ trái sang phải dừng khi `a[i] >= pivot`; cho `j` chạy từ phải sang trái dừng khi `a[j] <= pivot`.
   - Nếu `i <= j` thì đổi chỗ `a[i]` và `a[j]`, rồi tăng `i++`, giảm `j--`.
   - Đệ quy cho hai nửa: `if (left < j) quickSort(a, left, j);` và `if (i < right) quickSort(a, i, right);`.
   - **Cẩn thận:** Không dùng `<=` trong `while (a[i] < pivot)` hoặc `>=` trong `while (a[j] > pivot)` vì sẽ bị vượt biên mảng / lặp vô hạn.
3. **Hàm `timKiemNhiPhan` (Câu 5):**
   - Dùng y hệt Dạng 04: tìm thấy `mid` rồi loang sang trái và phải để in ra toàn bộ phần tử bằng `X`.
   - Với **Đề 73 (`int`)**, chỉ cần đổi `double` thành `int` và thay `fabs(a[mid] - x) < EPS` thành `a[mid] == x`.

---

## 3. Mẫu code C++ đầy đủ (Đề 74, 75 — số thực; Đề 73 đổi `double` thành `int`)

```cpp
#include <iostream>
#include <cmath>

using namespace std;

const int MAX = 1000;
const double EPS = 1e-6;

// Cau 1 (2 diem): Nhap mang gom n so thuc
void nhapMang(double a[], int &n) {
    cout << "Nhap so phan tu n = ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "a[" << i << "] = ";
        cin >> a[i];
    }
}

// Cau 2 (1 diem): Xuat mang n so thuc
void xuatMang(double a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << "\n";
}

// Cau 3 (1 diem): Kiem tra mang co sap xep tang dan hay khong
bool kiemTraTangDan(double a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (a[i] > a[i + 1]) return false;
    }
    return true;
}

// Cau 4 (3 diem): Sap xep nhanh Quick Sort (Chia de tri) theo chieu tang dan
void quickSort(double a[], int left, int right) {
    if (left >= right) return;

    double pivot = a[(left + right) / 2];
    int i = left, j = right;

    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) {
            double temp = a[i];
            a[i] = a[j];
            a[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j) quickSort(a, left, j);
    if (i < right) quickSort(a, i, right);
}

// Cau 5 (1.5 diem): Tim kiem nhi phan (Chia de tri) - in TAT CA phan tu bang X
void timKiemNhiPhan(double a[], int n, double x) {
    int left = 0, right = n - 1, pos = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (fabs(a[mid] - x) < EPS) {
            pos = mid;
            break;
        } else if (a[mid] < x) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (pos == -1) {
        cout << "Khong tim thay phan tu nao bang " << x << " trong mang.\n";
        return;
    }

    int l = pos;
    while (l > 0 && fabs(a[l - 1] - x) < EPS) l--;
    int r = pos;
    while (r < n - 1 && fabs(a[r + 1] - x) < EPS) r++;

    cout << "Tim thay " << (r - l + 1) << " phan tu bang " << x << " tai cac vi tri: ";
    for (int i = l; i <= r; i++) {
        cout << i << " (gia tri = " << a[i] << ")";
        if (i < r) cout << ", ";
    }
    cout << "\n";
}

// Cau 6 (1.5 diem): Ham chinh
int main() {
    double a[MAX];
    int n = 0;

    nhapMang(a, n);
    cout << "Mang vua nhap: ";
    xuatMang(a, n);

    if (kiemTraTangDan(a, n)) {
        cout << "Mang da duoc sap xep tang dan.\n";
    } else {
        cout << "Mang chua sap xep tang dan -> Tien hanh Quick Sort:\n";
        quickSort(a, 0, n - 1);
        cout << "Mang sau khi sap xep tang dan: ";
        xuatMang(a, n);
    }

    double x;
    cout << "Nhap gia tri X can tim: ";
    cin >> x;
    timKiemNhiPhan(a, n, x);

    return 0;
}
```
