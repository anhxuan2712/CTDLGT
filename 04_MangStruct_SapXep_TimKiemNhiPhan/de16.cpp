#include<iostream>
#include<string>
using namespace std;

struct sinhvien{
    int masv;
    string ten;
    string lop;
    float dtk;
};

void Nhap(sinhvien a[], int n){
    for(int i=0; i< n; i ++){
        cout<<"Nhap thong tin sinh vien thu "<<i+1<<endl;
        cout<<"Nhap ma sinh vien:";
        cin>>a[i].masv;
        cin.ignore();
        cout<<"Nhap ten sinh vien: ";
        getline(cin,a[i].ten);
        cout<<"Nhap lop: ";
        getline(cin,a[i].lop);
        cout<<"Nhap diem tong ket: ";
        cin>>a[i].dtk;
    }
}

void Xuat(sinhvien a[], int n){
    for(int i=0;i<n;i++){
        cout<<"Ma sinh vien: "<<a[i].masv<<endl;
        cout<<"Ten sinh vien: "<<a[i].ten<<endl;
        cout<<"Lop: "<<a[i].lop<<endl;
        cout<<"Diem tong ket: "<<a[i].dtk<<endl;
        cout<<"--------------------"<<endl;
    }
}

void SapXep(sinhvien a[], int n){
    for(int i=1,i<n;i++){
        sinhvien tmp=a[i];
        int j=i-1;
        while(j>=0&&a[j].dtk>tmp.dtk){
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=tmp;
    }
}

int main(){
    int n;
    cout<<"Nhap so luong sinh vien: ";
    cin>>n;
    sinhvien a[100];
    Nhap(a,n);
    cout<<"Danh sach sinh vien vua nhap\n";
    Xuat(a,n);
    SapXep(a,n);
    cout<<"Danh sach sinh vien sau khi sap xep tang dan theo diem tong ket\n";
    Xuat(a,n);
}