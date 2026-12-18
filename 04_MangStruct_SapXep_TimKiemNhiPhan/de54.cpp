#include<iostream>
#include<string>
using namespace std;

struct duan{
    int ma;
    string ten;
    float tongkinhphi;
};

void Nhap(duan a[], int n){
    for(int i=0; i< n; i++){
        cout<<"Nhap thong tin du an thu "<<i+1<<endl;
        cout<<"Nhap ma du an: ";
        cin>>a[i].ma;
        cin.ignore();
        cout<<"Nhap ten du an : ";
        getline(cin,a[i].ten);
        cout<<"Nhap tong kinh phi: ";
        cin>>a[i].tongkinhphi;
    }
}

void Xuat(duan a[], int n){
    for(int i=0; i< n; i++){
        cout<<"Ma du an: "<<a[i].ma<<endl;
        cout<<"Ten du an: "<<a[i].ten<<endl;
        cout<<"Tong kinh phi: "<<a[i].tongkinhphi<<endl;
        cout<<"-----------------------"<<endl;
    }
}

void SapXep(duan a[], int n){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-1-i;j++){
            if(a[j].tongkinhphi>a[j+1].tongkinhphi){
                swap(a[j],a[j+1]);
            }
        }
    }
}

int main(){
    int n;
    cout<<"Nhap so luong du an: ";
    cin>>n;
    duan a[100];
    Nhap(a,n);
    cout<<"Danh sach du an\n";
    Xuat(a,n);
    cout<<"Danh sach du an sap xep theo tong chi phi tang dan\n";
    SapXep(a,n);
    Xuat(a,n);
    return 0;

}