#include<iostream>
#include<string>
using namespace std;

struct vandongvien{
    int mavdv;
    string ten;
    int tuoi;
    float luong;
};

void Nhap(vandongvien a[],int n){
    for(int i=0; i<n;i++){
        cout<<"Nhap thong tin van dong vien thu "<<i+1<<endl;
        cout<<"Nhap ma van dong vien: ";
        cin>>a[i].mavdv;
        cin.ignore();
        cout<<"Nhap ten van dong vien: ";
        getline(cin,a[i].ten);
        cout<<"Nhap tuoi van dong vien: ";
        cin>>a[i].tuoi;
        cout<<"Nhap luong van dong vien: ";
        cin>>a[i].luong;
    }
}

void Xuat(vandongvien a[],int n){
    for(int i=0;i<n;i++){
        cout<<"Ma van dong vien: "<<a[i].mavdv<<endl;
        cout<<"Ten van dong vien: "<<a[i].ten<<endl;
        cout<<"Tuoi van dong vien: "<<a[i].tuoi<<endl;
        cout<<"Luong vàn dong vien: "<<a[i].luong<<endl;
    }
}

void SapXep(vandongvien a[], int n){
    for(int i=1;i<n;i++){
        vandongvien tmp=a[i];
        int j=i-1;
        while(j>=0 && a[j].luong>tmp.luong){
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=tmp;
    }
}

int main(){
    int n;
    cout<<"Nhap so luong van dong vien: ";
    cin>>n;
    vandongvien a[100];
    Nhap(a,n);
    cout<<"Danh sach van dong vien vua nhap: ";
    Xuat(a,n);
    SapXep(a,n);
    cout<<"Danh sach van dong vien sau khi sap xep tang dan theo luong:\n ";
    Xuat(a,n);
    return 0;
}