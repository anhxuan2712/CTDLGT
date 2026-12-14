# Ôn tập Thực hành — Cấu trúc Dữ liệu & Giải thuật Nâng cao

Bộ 85 đề thi thực hành kết thúc học phần (tách từ file gốc `DeThi_TH_CTDLDT_NC(90 đề - Updated 12.2023).pdf`, gồm Đề 01–75 và Bổ sung 1–10; trang 76 và 87 là trang trắng) được gom thành **6 thư mục theo đúng 6 dạng bài**.

Mỗi thư mục đều có sẵn:
- File **PDF đã tách riêng** đúng các đề thuộc dạng đó (giữ nguyên hình vẽ đồ thị và thang điểm).
- File **`README.md`** phân tích thang điểm từng câu, danh sách các đề, các lỗi dễ mất điểm, hướng dẫn cách cài đặt và **mẫu code C++ đầy đủ** để bạn học theo và tự gõ lại.
- File dữ liệu mẫu `Grap.txt` ở các thư mục đồ thị để bạn đối chiếu khi tự làm bài.

---

## Bản đồ 6 dạng đề thi

| Thư mục | Dạng bài & Thuật toán | Các đề | Số đề | Tỷ lệ |
| :--- | :--- | :--- | :-: | :-: |
| [01_DoThi_DuongDiNganNhat_Dijkstra](./01_DoThi_DuongDiNganNhat_Dijkstra/README.md) | Đồ thị vô hướng có trọng số dương, đọc `Grap.txt`, **Dijkstra** + truy vết | Đề 01 – 15 | 15 | 17.6% |
| [02_DoThi_TimKiemChieuRong_BFS](./02_DoThi_TimKiemChieuRong_BFS/README.md) | Đồ thị vô hướng không trọng số, ma trận kề `Grap.txt`, **BFS** + truy vết | Bổ sung 1 – 5 | 5 | 5.9% |
| [03_DoThi_TimKiemChieuSau_DFS](./03_DoThi_TimKiemChieuSau_DFS/README.md) | Đồ thị vô hướng không trọng số, ma trận kề `Grap.txt`, **DFS** + truy vết | Bổ sung 6 – 10 | 5 | 5.9% |
| [04_MangStruct_SapXep_TimKiemNhiPhan](./04_MangStruct_SapXep_TimKiemNhiPhan/README.md) | Mảng `struct` + **Insertion / Selection / Bubble Sort** + **Binary Search** | Đề 16 – 63 | 48 | 56.5% |
| [05_CayNhiPhanTimKiem_BST](./05_CayNhiPhanTimKiem_BST/README.md) | **Cây nhị phân tìm kiếm (BST)** với `struct` (5 thao tác cơ bản, không xóa nút) | Đề 64 – 72 | 9 | 10.6% |
| [06_MangSo_QuickSort_TimKiemNhiPhan](./06_MangSo_QuickSort_TimKiemNhiPhan/README.md) | Mảng số nguyên/thực + kiểm tra tăng dần + **Quick Sort** + **Binary Search** | Đề 73 – 75 | 3 | 3.5% |

---

## Thứ tự ưu tiên ôn tập đề xuất

1. **Ưu tiên 1 — Thư mục 04 (56.5% bộ đề):** Học thuộc khung nhập/xuất `struct` (tránh trôi lệnh `getline`, biết `struct Date`), 3 hàm sắp xếp cơ bản và Binary Search tìm **tất cả** phần tử bằng `X`.
2. **Ưu tiên 2 — Thư mục 01, 02, 03 (29.4% bộ đề):** Dùng chung 100% phần đọc file `Grap.txt` + hiển thị ma trận (riêng phần này đã chiếm **6.5/10 điểm** cả Câu 1, 2, 3), chỉ thay mỗi Câu 4 bằng `Dijkstra`, `BFS`, hoặc `DFS`.
3. **Ưu tiên 3 — Thư mục 05 (10.6% bộ đề):** Thuộc 5 hàm BST cơ bản (`khoiTao`, `taoNut`, `chenNut`, `timKiem`, `duyetLNR`), chú ý truyền tham chiếu con trỏ `Node* &root`.
4. **Ưu tiên 4 — Thư mục 06 (3.5% bộ đề):** Thuộc hàm `kiemTraTangDan` và `quickSort` (dùng lại Binary Search từ thư mục 04).

---

## Cách biên dịch & chạy thử mẫu code (macOS / Linux)

Mở Terminal tại thư mục của dạng bài muốn luyện, sau đó chạy:

```bash
g++ -std=c++11 main.cpp -o main && ./main
```

Trên Windows (Dev-C++ / Code::Blocks), chỉ cần mở file `main.cpp` (đảm bảo `Grap.txt` nằm cùng thư mục với file `.cpp`/`.exe` đối với nhóm Đồ thị) rồi nhấn **F11 (Compile & Run)**.
