#include <iostream>
#include <string>
#include <iomanip>

using namespace std;
struct SinhVien {
    int maSV;
    string tenSV;
    string lop;
    float diemTongKet;
    string hanhKiem;
};

struct Node {
    SinhVien data;
    Node *left;
    Node *right;
};

void khoiTao(Node* &root) {
    root = NULL;
}

Node* taoNut(const SinhVien &sv) {
    Node *p = new Node;
    p->data = sv;
    p->left = NULL;
    p->right = NULL;
    return p;
}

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

Node* timKiem(Node *root, int maCanTim) {
    if (root == NULL) return NULL;
    if (maCanTim == root->data.maSV) return root;
    if (maCanTim < root->data.maSV) return timKiem(root->left, maCanTim);
    return timKiem(root->right, maCanTim);
}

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

    int n;
    cout << "Nhap so luong sinh vien n = ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap sinh vien thu " << i + 1 << " ---\n";
        SinhVien sv = nhap1SV();
        chenNut(root, sv);
    }

    cout << "\n=== DANH SACH SINH VIEN TRONG CAY (DUYET LNR) ===\n";
    cout << left << setw(10) << "Ma SV"
         << setw(22) << "Ten sinh vien"
         << setw(12) << "Lop"
         << setw(10) << "Diem TK"
         << "Hanh kiem\n";
    cout << string(68, '-') << "\n";
    duyetCay(root);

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