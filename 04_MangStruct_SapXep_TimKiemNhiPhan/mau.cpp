#include<iostream>
#include<string>
using namespace std;

struct Sinhvien{
	int masv;
	string ten;
	string lop;
	float diemtk;
};

void Nhap(Sinhvien a[], int n){
	for(int i=0;i<n;i++){
		cout<<"Nhap thong tin sinh vien thu "<<i+1<<endl;
		cout<<"Nhap ma sinh vien: ";
		cin>>a[i].masv;
		cin.ignore();
		cout<<"Nhap ten sinh vien: ";
		getline(cin,a[i].ten);
		cout<<"Nhap lop: ";
		getline(cin,a[i].lop);
		cout<<"Nhap diem tong ket: ";
		cin>>a[i].diemtk;
	}
}

void Xuat(Sinhvien a[], int n){
	for(int i=0;i<n;i++){
		cout<<"Ma sinh vien: "<<a[i].masv<<endl;
		cout<<"Ten sinh vien: "<<a[i].ten<<endl;
		cout<<"Lop: "<<a[i].lop<<endl;
		cout<<"Diem tong ket: "<<a[i].diemtk<<endl;
		cout<<"--------------------"<<endl;
	}
}

void Sapxep(Sinhvien a[], int n){
	for(int i=1;i<n;i++){
		Sinhvien key=a[i];
		int j=i-1;
		while(j>=0&&a[j].diemtk>key.diemtk){
			a[j+1]=a[j];
			j--;
		}
		a[j+1]=key;
	}
}

void Timkiem(Sinhvien a[], int n, float x){
	int l=0, r=n-1;
	int pos=-1;
	while(l<=r){
		int mid=(l+r)/2;
		if(a[mid].diemtk==x){
			pos=mid;
			break;
		}
		else if(a[mid].diemtk<x){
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
		while(i>0&&a[i-1].diemtk==x){
			i--;
		}
		int j=pos;
		while(j<n-1&&a[j+1].diemtk==x){
			j++;
		}
		for(int k=i;k<=j;k++){
			cout<<"Ma sinh vien: "<<a[k].masv<<endl;
			cout<<"Ten sinh vien: "<<a[k].ten<<endl;
			cout<<"Lop: "<<a[k].lop<<endl;
			cout<<"Diem tong ket: "<<a[k].diemtk<<endl;
			cout<<"--------------------"<<endl;
		}
	}
}

int main(){
	int n;
	cout<<"Nhap so luong sinh vien: ";
	cin>>n;
	Sinhvien a[100];
	
	Nhap(a,n);
	
	cout<<"Danh sach sinh vien vua nhap\n";
	Xuat(a,n);
	
	Sapxep(a,n);
	cout<<"Danh sach sinh vien sau khi sap xep tang dan theo diem tong ket\n";
	Xuat(a,n);
	
	float x;
	cout<<"Nhap diem tong ket X can tim: ";
	cin>>x;
	cout<<"Danh sach sinh vien co diem tong ket bang "<<x<<endl;
	Timkiem(a,n,x);
	
	return 0;
}
