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
    for(int i=1;i<n;i++){
        sinhvien tmp=a[i];
        int j=i-1;
        while(j>=0&&a[j].dtk>tmp.dtk){
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=tmp;
    }
}

void TimKiem(sinhvien a[], int n, float x){
    int l=0, r=n-1;
    int pos=-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(a[mid].dtk==x){
            pos=mid;
            break;
        }
        else if(a[mid].dtk<x){
            l=mid+1;
        }
        else{
            r=mid-1;
        }
    }
    if(pos==-1){
        cout<<"Khong tim thay sinh vien co diem tong ket bang "<<x<<"!\n";
    }
    else{
        int i=pos;
        while(i>0&&a[i-1].dtk==x){
            i--;
        }
        int j=pos;
        while(j<n-1&&a[j+1].dtk==x){
            j++;
        }
        for(int k=i;k<=j;k++){
            cout<<"Ma sinh vien: "<<a[k].masv<<endl;
            cout<<"Ten sinh vien: "<<a[k].ten<<endl;
            cout<<"Lop: "<<a[k].lop<<endl;
            cout<<"Diem tong ket: "<<a[k].dtk<<endl;
            cout<<"--------------------"<<endl;
        }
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
    float x;
    cout<<"Nhap diem tong ket X can tim: ";
    cin>>x;
    cout<<"Danh sach sinh vien co diem tong ket bang "<<x<<endl;
    TimKiem(a,n,x);
    return 0;
}