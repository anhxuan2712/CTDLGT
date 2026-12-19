#include<iostream>
#include<string>
using namespace std;

struct sinhvien{
	int masv;
	string tensv;
	string lop;
	float dtk;
	string hanhkiem;
};

struct node{
	sinhvien data;
	node* pleft;
	node* pright;
};

typedef node* tree;

void taotree(tree &t){
	t=NULL;
}

node* taonode(sinhvien x){
	node* p=new node;
	if(p==NULL){
		cout<<"Khong du bo nho!";
		return NULL;
	}
	p->data=x;
	p->pleft=NULL;
	p->pright=NULL;
	return p;
}

void chennode(tree &t, node* p){
	if(t==NULL){
		t=p;
		return;
	}
	if(p->data.masv<t->data.masv){
		chennode(t->pleft,p);
	}
	else if(p->data.masv>t->data.masv){
		chennode(t->pright,p)
	}
}

sinhvien nhap(){
	sinhvien sv;
	cout<<"Nhap ma sinh vien: ";
	cin>>sv.masv;
	cin.ignore();
	cout<<"Nhap ten sinh vien: ";
	getline(cin,sv.tensv);
	cout<<"Nhap lop: ";
	getline(cin,sv.lop);
	cout<<"Nhap diem tong ket: ";
	cin>>sv.dtk;
	cin.ignore();
	cout<<"Nhap hanh kiem: ";
	getline(cin,sv.hanhkiem);
	return sv;
}

void duyet(tree t){
	if(t!NULL){
		duyet(t->pleft);
		cout<<"Ma sinh vien: "<<t->data.masv<<endl;
		cout<<"Ten sinh vien: "<<t->data.tensv<<endl;
		cout<<"Lop: "<<t->data.lop<<endl;
		cout<<"Diem tong ket: "<<t->data.dtk<<endl;
		cout<<"Hanh kiem: "<<t->data.hanhkiem<<endl;
		cout<<endl;
		duyet(t->pright);
	}
}

Timkiem