# Dạng 05: Cây nhị phân tìm kiếm (BST) với `struct`

- **File đề thi đã tách:** [DeThi_64-72_BST.pdf](./DeThi_64-72_BST.pdf) (9 đề: Đề 64 → Đề 72).

---

## 1. Cấu trúc điểm chung của cả 9 đề

Cả 9 đề đều có **cùng 5 câu** và **KHÔNG yêu cầu xóa nút**:
- **Câu 1 (2.0 điểm):** Định nghĩa cấu trúc `struct` đối tượng.
- **Câu 2 (5.0 điểm — chiếm nửa số điểm!):** Cài đặt BST dùng **mã (kiểu số nguyên)** làm trường khóa với đúng **5 thao tác**:
  1. Khởi tạo cây (`khoiTao`)
  2. Tạo mới một nút chứa dữ liệu (`taoNut`)
  3. Chèn nút vào cây (`chenNut`)
  4. Tìm kiếm phần tử trong cây (`timKiem`)
  5. Duyệt cây (`duyetCay`)
- **Câu 3 (1.0 điểm):** Trong `main()`, nhập vào cây BST gồm `n` đối tượng.
- **Câu 4 (1.0 điểm):** Trong `main()`, gọi hàm duyệt cây liệt kê tất cả đối tượng.
- **Câu 5 (1.0 điểm):** Trong `main()`, nhập vào một mã số, gọi hàm tìm kiếm; in thông tin nếu thấy, ngược lại thông báo không có trong cây.

### Danh sách 9 đề trong nhóm

| Đề | Đối tượng `struct` | Trường khóa (`int`) | Ghi chú các trường dữ liệu |
| :-: | :--- | :--- | :--- |
| **64** | **Sinh viên** | `maSV` | Mã SV, Tên, Lớp, Điểm TK, **Hạnh kiểm** (Tốt/Khá/Trung bình/Yếu) |
| **65** | **Hàng hóa** | `maHH` | Mã HH, Tên, **Ngày xuất hàng (`Date`)**, Giá xuất |
| **66** | **Khách hàng** | `maKH` | Mã KH, Tên, SĐT, Tổng tiền thanh toán |
| **67** | **Nhân viên** | `maNV` | Mã NV, Họ tên, **Ngày sinh (`Date`)**, Lương |
| **68** | **Tài liệu** | `maTL` | Mã TL, Tên, Năm xuất bản, Giá bán |
| **69** | **Vé máy bay** | `maVe` | Mã vé, Điểm khởi hành, Điểm đến, Giá vé |
| **70** | **Dự án** | `maDA` | Mã DA, Tên, Tổng kinh phí |
| **71** | **Vận động viên** | `maVDV` | Mã VĐV, Tên, Tuổi, Lương |
| **72** | **Môn học** | `maMH` | Mã MH, Tên, Số tín chỉ, Số tiết đã giảng dạy |

---

## 2. Hướng dẫn & các lỗi rất dễ mắc với con trỏ BST

1. **Quên dấu `&` ở hàm `khoiTao` và `chenNut` (lỗi hay gặp nhất!):**
   - Trong C++, phải viết `void khoiTao(Node* &root)` và `void chenNut(Node* &root, ...)`.
   - Nếu viết thiếu `&` thì khi chèn xong, biến `root` ở hàm `main()` vẫn là `NULL` và cây bị rỗng.
2. **Định nghĩa `Node` luôn gồm 3 thành phần:** `data` (kiểu `struct` của đề), `Node *left`, `Node *right`.
3. **Nên dùng duyệt LNR (Trung thứ tự):**
   - `duyetCay(root->left)` → in `root->data` → `duyetCay(root->right)`.
   - Kết quả in ra sẽ tự động sắp xếp theo **mã khóa tăng dần**, rất dễ kiểm tra đúng/sai khi chạy thử.
   - *(Nếu muốn duyệt tiền thứ tự NLR hoặc hậu thứ tự LRN chỉ cần đổi vị trí dòng in `root->data` lên đầu hoặc xuống cuối).*
4. **Nhớ `cin.ignore()` trước `getline`:** Đặc biệt ở Đề 64 (Sinh viên) có 2 chỗ phải `cin.ignore()` — sau khi nhập `maSV` và sau khi nhập `diemTongKet` (trước khi nhập `hanhKiem`).

---

## 3. Mẫu code C++ đầy đủ (Ví dụ: Đề 64 — Sinh viên)

```cpp
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Cau 1 (2 diem): Dinh nghia cau truc Sinh vien (De 64)
struct SinhVien {
    int maSV;           // Truong Khoa (Key)
    string tenSV;
    string lop;
    float diemTongKet;
    string hanhKiem;    // Tot, Kha, Trung binh, Yeu
};

struct Node {
    SinhVien data;
    Node *left;
    Node *right;
};

// =======================================================
// Cau 2 (5 diem): 5 THAO TAC CO BAN TREN BST
// =======================================================

// 1) Khoi tao cay rong
void khoiTao(Node* &root) {
    root = NULL;
}

// 2) Tao moi mot nut chua du lieu
Node* taoNut(const SinhVien &sv) {
    Node *p = new Node;
    p->data = sv;
    p->left = NULL;
    p->right = NULL;
    return p;
}

// 3) Chen nut vao cay (chu y truyen tham chieu Node* &root)
void chenNut(Node* &root, const SinhVien &sv) {
    if (root == NULL) {
        root = taoNut(sv);
        return;
    }
    if (sv.maSV < root->data.maSV) {
        chenNut(root->left, sv);
    } else if (sv.maSV > root->data.maSV) {
        chenNut(root->right, sv);
    } else {
        cout << "Ma sinh vien " << sv.maSV << " da ton tai, bo qua!\n";
    }
}

// 4) Tim kiem phan tu trong cay theo ma khoa (Chia de tri)
Node* timKiem(Node *root, int maCanTim) {
    if (root == NULL) return NULL;
    if (maCanTim == root->data.maSV) return root;
    if (maCanTim < root->data.maSV) return timKiem(root->left, maCanTim);
    return timKiem(root->right, maCanTim);
}

// Ham ho tro nhap / xuat 1 sinh vien
SinhVien nhap1SV() {
    SinhVien sv;
    cout << "Ma sinh vien: ";
    cin >> sv.maSV;
    cin.ignore();
    cout << "Ten sinh vien: ";
    getline(cin, sv.tenSV);
    cout << "Lop: ";
    getline(cin, sv.lop);
    cout << "Diem tong ket: ";
    cin >> sv.diemTongKet;
    cin.ignore();
    cout << "Hanh kiem (Tot/Kha/Trung binh/Yeu): ";
    getline(cin, sv.hanhKiem);
    return sv;
}

void xuat1SV(const SinhVien &sv) {
    cout << left << setw(10) << sv.maSV
         << setw(22) << sv.tenSV
         << setw(12) << sv.lop
         << setw(10) << fixed << setprecision(2) << sv.diemTongKet
         << sv.hanhKiem << "\n";
}

// 5) Duyet cay theo thu tu giua LNR (in ra theo Ma SV tang dan)
void duyetCay(Node *root) {
    if (root == NULL) return;
    duyetCay(root->left);
    xuat1SV(root->data);
    duyetCay(root->right);
}

void giaiPhong(Node* &root) {
    if (root == NULL) return;
    giaiPhong(root->left);
    giaiPhong(root->right);
    delete root;
    root = NULL;
}

int main() {
    Node *root;
    khoiTao(root);

    // Cau 3 (1 diem): Nhap vao cay BST gom n sinh vien
    int n;
    cout << "Nhap so luong sinh vien n = ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap sinh vien thu " << i + 1 << " ---\n";
        SinhVien sv = nhap1SV();
        chenNut(root, sv);
    }

    // Cau 4 (1 diem): Duyet cay liet ke toan bo sinh vien
    cout << "\n=== DANH SACH SINH VIEN TRONG CAY (DUYET LNR) ===\n";
    cout << left << setw(10) << "Ma SV"
         << setw(22) << "Ten sinh vien"
         << setw(12) << "Lop"
         << setw(10) << "Diem TK"
         << "Hanh kiem\n";
    cout << string(68, '-') << "\n";
    duyetCay(root);

    // Cau 5 (1 diem): Nhap ma SV can tim va hien thi ket qua
    int maTim;
    cout << "\nNhap ma sinh vien can tim: ";
    cin >> maTim;
    Node *kq = timKiem(root, maTim);
    if (kq != NULL) {
        cout << "Tim thay sinh vien:\n";
        xuat1SV(kq->data);
    } else {
        cout << "Khong co sinh vien co ma " << maTim << " trong cay!\n";
    }

    giaiPhong(root);
    return 0;
}
```
