#include<iostream>
#include<string>
using namespace std;

struct Sinhvien{
	int masv;
	string ten;
	string lop;
	float diemtk;
	string hanhkiem;
};

struct Node{
	Sinhvien data;
	Node* pLeft;
	Node* pRight;
};

typedef Node* Tree;

void Taotree(Tree &t){
	t=NULL;
}

Node* Taonode(Sinhvien x){
	Node* p=new Node;
	if(p==NULL){
		cout<<"Khong du bo nho!";
		return NULL;
	}
	p->data=x;
	p->pLeft=NULL;
	p->pRight=NULL;
	return p;
}

void Chennode(Tree &t, Node* p){
	if(t==NULL){
		t=p;
		return;
	}
	if(p->data.masv < t->data.masv){
		Chennode(t->pLeft,p);
	}
	else if(p->data.masv > t->data.masv){
		Chennode(t->pRight,p);
	}
}

Sinhvien Nhap(){
	Sinhvien sv;
	cout<<"Nhap ma sinh vien: ";
	cin>>sv.masv;
	cin.ignore();
	cout<<"Nhap ten sinh vien: ";
	getline(cin,sv.ten);
	cout<<"Nhap lop: ";
	getline(cin,sv.lop);
	cout<<"Nhap diem tong ket: ";
	cin>>sv.diemtk;
	cin.ignore();
	cout<<"Nhap hanh kiem (Tot/Kha/Trung binh/Yeu): ";
	getline(cin,sv.hanhkiem);
	return sv;
}

void Duyet(Tree t){
	if(t!=NULL){
		cout<<"Ma sinh vien: "<<t->data.masv<<endl;
		cout<<"Ten sinh vien: "<<t->data.ten<<endl;
		cout<<"Lop: "<<t->data.lop<<endl;
		cout<<"Diem tong ket: "<<t->data.diemtk<<endl;
		cout<<"Hanh kiem: "<<t->data.hanhkiem<<endl;
		cout<<"--------------------"<<endl;
		Duyet(t->pLeft);
		Duyet(t->pRight);
	}
}

Node* Timkiem(Tree t, int ma){
	if(t==NULL){
		return NULL;
	}
	if(ma == t->data.masv){
		return t;
	}
	if(ma < t->data.masv){
		return Timkiem(t->pLeft,ma);
	}
	return Timkiem(t->pRight,ma);
}

int main(){
	Tree t;
	Taotree(t);
	do{
		int n;
		cout<<"Nhap so luong sinh vien: ";
		cin>>n;
		if(n<=0){
			cout<<"So luong sinh vien phai lon hon 0. Nhap lai!\n";
		}
	}while(n<=0);
	for(int i=0;i<n;i++){
		cout<<"Nhap thong tin sinh vien thu "<<i+1<<endl;
		Sinhvien sv=Nhap();
		Node* p=Taonode(sv);
		Chennode(t,p);
	}

	cout<<"Danh sach sinh vien trong cay\n";
	Duyet(t);

	int ma;
	cout<<"Nhap ma sinh vien can tim: ";
	cin>>ma;
	Node* kq=Timkiem(t,ma);
	if(kq!=NULL){
		cout<<"Thong tin sinh vien co ma "<<ma<<endl;
		cout<<"Ma sinh vien: "<<kq->data.masv<<endl;
		cout<<"Ten sinh vien: "<<kq->data.ten<<endl;
		cout<<"Lop: "<<kq->data.lop<<endl;
		cout<<"Diem tong ket: "<<kq->data.diemtk<<endl;
		cout<<"Hanh kiem: "<<kq->data.hanhkiem<<endl;
		cout<<"--------------------"<<endl;
	}
	else{
		cout<<"Khong co sinh vien trong cay!\n";
	}

	return 0;
}
