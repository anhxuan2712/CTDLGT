# Dạng 04: Mảng Cấu trúc (`struct`) + Sắp xếp + Tìm kiếm nhị phân

- **File đề thi đã tách (48 đề = 56.5% toàn bộ ngân hàng đề):**
  - [DeThi_16-31_InsertionSort.pdf](./DeThi_16-31_InsertionSort.pdf) — 16 đề dùng **Sắp xếp chèn trực tiếp (Insertion Sort)** *(Đề 16 không chỉ định tên)*.
  - [DeThi_32-47_SelectionSort.pdf](./DeThi_32-47_SelectionSort.pdf) — 16 đề dùng **Sắp xếp chọn trực tiếp (Selection Sort)**.
  - [DeThi_48-63_BubbleSort.pdf](./DeThi_48-63_BubbleSort.pdf) — 16 đề dùng **Sắp xếp nổi bọt (Bubble Sort)**.

---

## 1. Cấu trúc điểm chung của cả 48 đề

- **Câu 1 (2.0 điểm):** Định nghĩa cấu trúc `struct` gồm đúng các trường đề cho.
- **Câu 2 (2.0 điểm):** Viết hàm nhập mảng gồm `n` phần tử.
- **Câu 3 (1.0 điểm):** Viết hàm xuất mảng gồm `n` phần tử.
- **Câu 4 (2.0 điểm):** Viết hàm sắp xếp mảng **tăng dần** theo 1 trường khóa bằng đúng thuật toán yêu cầu (`Insertion` / `Selection` / `Bubble`).
- **Câu 5 (1.5 điểm):** Áp dụng chia để trị (**Tìm kiếm nhị phân**), viết hàm tìm kiếm **các** phần tử có khóa bằng `X`.
- **Câu 6 (1.5 điểm):** Viết `main()` gọi nhập → xuất → sắp xếp → nhập `X` và tìm kiếm.

### Bảng tra cứu đủ 16 đối tượng `struct` (lặp lại trên cả 3 nhóm sắp xếp)

| STT | Đối tượng | Insertion | Selection | Bubble | Các trường dữ liệu | Khóa sắp xếp & tìm kiếm |
| :-: | :--- | :-: | :-: | :-: | :--- | :--- |
| 1 | **Sinh viên** | 16* | 32 | 48 | Mã SV (`int`), Tên (`string`), Lớp (`string`), Điểm TK (`float`) | Điểm tổng kết |
| 2 | **Hàng hóa** | 17 | 33 | 49 | Mã HH (`int`), Tên (`string`), **Ngày xuất (`Date`)**, Giá xuất (`float`) | Giá xuất hàng đi |
| 3 | **Khách hàng** | 18 | 34 | 50 | Mã KH (`int`), Tên (`string`), SĐT (`string`), Tổng tiền (`double`) | Tổng tiền thanh toán |
| 4 | **Nhân viên** | 19 | 35 | 51 | Mã NV (`int`), Họ tên (`string`), **Ngày sinh (`Date`)**, Lương (`float`) | Lương |
| 5 | **Tài liệu** | 20 | 36 | 52 | Mã TL (`int`), Tên (`string`), Năm XB (`int`), Giá bán (`float`) | Giá bán |
| 6 | **Vé máy bay** | 21 | 37 | 53 | Mã vé (`int`), Điểm khởi hành (`string`), Điểm đến (`string`), Giá vé (`float`) | Giá vé |
| 7 | **Dự án** | 22 | 38 | 54 | Mã DA (`int`), Tên DA (`string`), Tổng kinh phí (`float`) | Tổng kinh phí |
| 8 | **Vận động viên** | 23 | 39 | 55 | Mã VĐV (`int`), Tên (`string`), Tuổi (`int`), Lương (`float`) | Lương |
| 9 | **Môn học** | 24 | 40 | 56 | Mã MH (`int`), Tên (`string`), Số tín chỉ (`int`), Số tiết đã dạy (`int`) | Số tiết đã giảng dạy |
| 10 | **Công nhân** | 25 | 41 | 57 | Mã CN (`int`), Tên (`string`), Tuổi (`int`), Lương (`float`) | Tuổi |
| 11 | **Sách** | 26 | 42 | 58 | Mã sách (`int`), Tên (`string`), Năm XB (`int`), Giá thành/bán (`float`) | Giá bán |
| 12 | **Học viên** | 27 | 43 | 59 | Mã HV (`int`), Tên (`string`), Năm sinh (`int`), Điểm TK (`float`) | Điểm tổng kết |
| 13 | **Vé tàu** | 28 | 44 | 60 | Mã vé (`int`), Ga khởi hành (`string`), Ga đến (`string`), Giá vé (`float`) | Giá vé *(Câu 6 in nhầm "học viên")* |
| 14 | **Thiết bị** | 29 | 45 | 61 | Mã TB (`int`), Tên (`string`), **Ngày SX (`Date`)**, Giá TB (`float`) | Giá thiết bị *(Câu 6 in nhầm "giá xuất hàng")* |
| 15 | **Công trình** | 30 | 46 | 62 | Mã CT (`int`), Tên (`string`), Tổng kinh phí (`float`) | Tổng kinh phí |
| 16 | **Sản phẩm** | 31 | 47 | 63 | Mã SP (`int`), Tên (`string`), **Ngày SX (`Date`)**, Giá thành (`float`) | Giá thành |

---

## 2. Những lỗi kinh điển cần tránh khi đi thi

1. **Lỗi trôi lệnh `getline`:** Sau khi dùng `cin >> ma;`, ký tự Enter (`\n`) vẫn còn trong bộ đệm. Phải gọi `cin.ignore();` ngay trước `getline(cin, ten);`.
2. **Lỗi Binary Search chỉ in 1 phần tử:** Đề ghi rõ *"tìm kiếm **các** sinh viên/hàng hóa... bằng X"*. Sau khi tìm thấy `pos = mid`, phải loang sang trái (`l--`) và sang phải (`r++`) vì các phần tử cùng giá trị nằm **liền kề nhau** trong mảng đã sắp xếp.
3. **Lỗi trùng tên biến `left` với `std::left`:** Nếu trong hàm tìm kiếm có biến cục bộ tên `left` thì khi căn lề bảng phải ghi rõ `std::left` (hoặc đặt tên biến là `dau`, `cuoi`).
4. **Lỗi so sánh số thực `float`/`double`:** Dùng `fabs(a[mid].diem - x) < 1e-5f` (thư viện `<cmath>`). Với khóa kiểu `int` (Tuổi, Số tiết), dùng `==` trực tiếp.
5. **Kiểu ngày/tháng/năm (Hàng hóa, Nhân viên, Thiết bị, Sản phẩm):** Định nghĩa thêm `struct Date { int ngay, thang, nam; };` (xem mục 4 bên dưới).

---

## 3. Mẫu code C++ đầy đủ (Ví dụ: Sinh viên — kèm đủ 3 hàm sắp xếp)

Khi đi thi chỉ cần giữ đúng 1 hàm sắp xếp đề yêu cầu và đổi tên `struct` / trường khóa cho khớp đề:

```cpp
#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>

using namespace std;

const int MAX = 100;
const float EPS = 1e-5f;

// Cau 1 (2 diem): Dinh nghia cau truc Sinh vien (De 16, 32, 48)
struct SinhVien {
    int maSV;
    string tenSV;
    string lop;
    float diemTongKet;
};

// Cau 2 (2 diem): Nhap mang gom n sinh vien
void nhapMang(SinhVien a[], int &n) {
    cout << "Nhap so luong sinh vien n = ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap sinh vien thu " << i + 1 << " ---\n";
        cout << "Ma sinh vien: ";
        cin >> a[i].maSV;
        cin.ignore(); // Xoa ky tu '\n' truoc khi dung getline
        cout << "Ten sinh vien: ";
        getline(cin, a[i].tenSV);
        cout << "Lop: ";
        getline(cin, a[i].lop);
        cout << "Diem tong ket: ";
        cin >> a[i].diemTongKet;
    }
}

// Cau 3 (1 diem): Xuat mang n sinh vien
void xuat1SV(const SinhVien &sv) {
    cout << std::left << setw(10) << sv.maSV
         << setw(25) << sv.tenSV
         << setw(15) << sv.lop
         << fixed << setprecision(2) << sv.diemTongKet << "\n";
}

void xuatMang(SinhVien a[], int n) {
    cout << std::left << setw(10) << "Ma SV"
         << setw(25) << "Ten sinh vien"
         << setw(15) << "Lop"
         << "Diem TK\n";
    cout << string(60, '-') << "\n";
    for (int i = 0; i < n; i++) {
        xuat1SV(a[i]);
    }
}

// =========================================================================
// Cau 4 (2 diem): CHON 1 TRONG 3 HAM SAP XEP TANG DAN THEO YEU CAU CUA DE
// =========================================================================

// (1) Insertion Sort - Sap xep chen truc tiep (De 16..31)
void insertionSort(SinhVien a[], int n) {
    for (int i = 1; i < n; i++) {
        SinhVien key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].diemTongKet > key.diemTongKet) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// (2) Selection Sort - Sap xep chon truc tiep (De 32..47)
void selectionSort(SinhVien a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j].diemTongKet < a[minIdx].diemTongKet) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            SinhVien temp = a[i];
            a[i] = a[minIdx];
            a[minIdx] = temp;
        }
    }
}

// (3) Bubble Sort - Sap xep noi bot (De 48..63)
void bubbleSort(SinhVien a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j].diemTongKet > a[j + 1].diemTongKet) {
                SinhVien temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

// Cau 5 (1.5 diem): Tim kiem nhi phan (Chia de tri) - in TAT CA phan tu bang X
void timKiemNhiPhan(SinhVien a[], int n, float x) {
    int dau = 0, cuoi = n - 1;
    int pos = -1;

    while (dau <= cuoi) {
        int mid = dau + (cuoi - dau) / 2;
        if (fabs(a[mid].diemTongKet - x) < EPS) {
            pos = mid;
            break;
        } else if (a[mid].diemTongKet < x) {
            dau = mid + 1;
        } else {
            cuoi = mid - 1;
        }
    }

    if (pos == -1) {
        cout << "Khong tim thay sinh vien nao co diem tong ket bang " << x << ".\n";
        return;
    }

    // Do mang da sap xep, mo rong sang trai va sang phai de in het cac phan tu trung X
    int l = pos;
    while (l > 0 && fabs(a[l - 1].diemTongKet - x) < EPS) l--;
    int r = pos;
    while (r < n - 1 && fabs(a[r + 1].diemTongKet - x) < EPS) r++;

    cout << "Cac sinh vien co diem tong ket bang " << x << ":\n";
    cout << std::left << setw(10) << "Ma SV"
         << setw(25) << "Ten sinh vien"
         << setw(15) << "Lop"
         << "Diem TK\n";
    cout << string(60, '-') << "\n";
    for (int i = l; i <= r; i++) {
        xuat1SV(a[i]);
    }
}

// Cau 6 (1.5 diem): Ham chinh
int main() {
    SinhVien a[MAX];
    int n = 0;

    nhapMang(a, n);
    cout << "\n=== DANH SACH SINH VIEN VUA NHAP ===\n";
    xuatMang(a, n);

    // Doi ten ham thanh selectionSort hoac bubbleSort tuy de
    insertionSort(a, n);
    cout << "\n=== DANH SACH SAU KHI SAP XEP TANG DAN THEO DIEM ===\n";
    xuatMang(a, n);

    float x;
    cout << "\nNhap diem tong ket X can tim: ";
    cin >> x;
    timKiemNhiPhan(a, n, x);

    return 0;
}
```

---

## 4. Mẫu bổ sung: Cách viết `struct Date` (cho Hàng hóa, Nhân viên, Thiết bị, Sản phẩm)

```cpp
struct Date {
    int ngay;
    int thang;
    int nam;
};

struct HangHoa {
    int maHH;
    string tenHH;
    Date ngayXuat;
    float giaXuat; // trieu dong
};

// Khi nhap:
cout << "Ngay xuat (nhap ngay thang nam, VD 10 10 2000): ";
cin >> a[i].ngayXuat.ngay >> a[i].ngayXuat.thang >> a[i].ngayXuat.nam;

// Khi xuat dang dd/mm/yyyy:
cout << right << setfill('0') << setw(2) << h.ngayXuat.ngay << "/"
     << setw(2) << h.ngayXuat.thang << "/"
     << setw(4) << h.ngayXuat.nam << setfill(' ');
```
