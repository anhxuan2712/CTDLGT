#include<iostream>
using namespace std;

void Nhap(int a[], int n){
	for(int i=0;i<n;i++){
		cout<<"Nhap a["<<i<<"]: ";
		cin>>a[i];
	}
}

void Xuat(int a[], int n){
	for(int i=0;i<n;i++){
		cout<<a[i]<<" ";
	}
	cout<<endl;
}

bool KiemTraTangDan(int a[], int n){
	for(int i=0;i<n-1;i++){
		if(a[i]>a[i+1]){
			return false;
		}
	}
	return true;
}

void QuickSort(int a[], int l, int r){
	if(l>=r) return;
	int pivot=a[(l+r)/2];
	int i=l, j=r;
	while(i<=j){
		while(a[i]<pivot) i++;
		while(a[j]>pivot) j--;
		if(i<=j){
			swap(a[i],a[j]);
			i++;
			j--;
		}
	}
	if(l<j) QuickSort(a,l,j);
	if(i<r) QuickSort(a,i,r);
}

void TimKiem(int a[], int n, int x){
	int l=0, r=n-1;
	int pos=-1;
	while(l<=r){
		int mid=(l+r)/2;
		if(a[mid]==x){
			pos=mid;
			break;
		}
		else if(a[mid]<x){
			l=mid+1;
		}
		else{
			r=mid-1;
		}
	}
	if(pos==-1){
		cout<<"Khong tim thay so nguyen nao bang "<<x<<"!\n";
	}
	else{
		int i=pos;
		while(i>0&&a[i-1]==x){
			i--;
		}
		int j=pos;
		while(j<n-1&&a[j+1]==x){
			j++;
		}
		cout<<"Cac so nguyen bang "<<x<<" trong mang:\n";
		for(int k=i;k<=j;k++){
			cout<<"a["<<k<<"] = "<<a[k]<<endl;
		}
	}
}

int main(){
	int n;
	cout<<"Nhap so luong phan tu: ";
	cin>>n;
	int a[100];
	
	Nhap(a,n);
	
	cout<<"Mang vua nhap: ";
	Xuat(a,n);
	
	if(KiemTraTangDan(a,n)){
		cout<<"Mang da duoc sap xep tang dan\n";
	}
	else{
		cout<<"Mang chua duoc sap xep tang dan\n";
		QuickSort(a,0,n-1);
		cout<<"Mang sau khi sap xep tang dan: ";
		Xuat(a,n);
	}
	
	int x;
	cout<<"Nhap gia tri X can tim: ";
	cin>>x;
	TimKiem(a,n,x);
	
	return 0;
}
