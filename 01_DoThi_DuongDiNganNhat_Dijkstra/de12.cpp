#include<iostream>
#include<fstream>
#include<string>
using namespace std;

const int INF=1000000000;
string tenDinh[7]={"A","B","C","D","E","G","H"};

void Nhap(int A[100][100], int &n){
	ifstream f("Grap.txt");
	if(!f.is_open()){
		cout<<"Khong mo duoc file Grap.txt!\n";
		return;
	}
	f>>n;
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			f>>A[i][j];
		}
	}
	f.close();
}

void HienThi(int A[100][100], int n){
	cout<<"So dinh: "<<n<<endl;
	cout<<"Ma tran trong so:\n\t";
	for(int j=0;j<n;j++){
		cout<<tenDinh[j]<<"\t";
	}
	cout<<endl;
	for(int i=0;i<n;i++){
		cout<<tenDinh[i]<<"\t";
		for(int j=0;j<n;j++){
			cout<<A[i][j]<<"\t";
		}
		cout<<endl;
	}
}

void TimDuongDi(int A[100][100], int n, int u, int v){
	int dist[100], truoc[100];
	bool daChot[100];
	for(int i=0;i<n;i++){
		dist[i]=INF;
		truoc[i]=-1;
		daChot[i]=false;
	}
	dist[u]=0;

	for(int buoc=0;buoc<n;buoc++){
		int k=-1, minDist=INF;
		for(int i=0;i<n;i++){
			if(!daChot[i]&&dist[i]<minDist){
				minDist=dist[i];
				k=i;
			}
		}
		if(k==-1) break;
		daChot[k]=true;
		if(k==v) break;

		for(int j=0;j<n;j++){
			if(!daChot[j]&&A[k][j]>0&&dist[k]+A[k][j]<dist[j]){
				dist[j]=dist[k]+A[k][j];
				truoc[j]=k;
			}
		}
	}

	if(dist[v]==INF){
		cout<<"Khong co duong di tu "<<tenDinh[u]<<" den "<<tenDinh[v]<<endl;
		return;
	}

	int path[100], len=0;
	for(int cur=v;cur!=-1;cur=truoc[cur]){
		path[len++]=cur;
	}
	cout<<"Duong di ngan nhat tu "<<tenDinh[u]<<" den "<<tenDinh[v]<<": ";
	for(int i=len-1;i>=0;i--){
		cout<<tenDinh[path[i]];
		if(i>0) cout<<" -> ";
	}
	cout<<"\nTong do dai: "<<dist[v]<<endl;
}

int main(){
	int A[100][100], n=0;
	Nhap(A,n);
	HienThi(A,n);
	cout<<endl;
	TimDuongDi(A,n,0,6); // Tim duong di tu A (0) den H (6)
	return 0;
}
