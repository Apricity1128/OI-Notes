#include <bits/stdc++.h>
#define int long long
#define db if(1)
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("thursday.in","r",stdin);
	freopen("thursday.out","w",stdout);
}
const int N=1e5+100;
int a[N],b[N],c[N];
int n,m,q;
const int SN=410;
struct FK1{
	//O(1) 区间和，O(sqrt) 单点修改
	int sn,num,blk[N],lft[SN],qz1[SN],qz2[SN][N];
	void init() {
		sn=sqrt(n+1),num=(n+sn-1)/sn; 
		db cout<<sn<<"! "<<num<<endl;
		for(int i=1;i<=n;i++) blk[i]=(i-1)/sn+1;
		for(int i=1;i<=num;i++) lft[i]=(i-1)*sn+1;
		lft[num+1]=n+1;
	} 
	void add(int x,int y) {
		for(int i=blk[x];i<=num;i++) {
			qz1[i]+=y;
		}
		for(int i=x;i<=lft[blk[x]+1]-1;i++) {
		db	if(x==2) cout<<i<<"wxx\n"; 
			qz2[blk[x]][i]+=y;
		}
	}
	#define R(x) (lft[blk[x]+1]-1)
	int query(int l,int r) {
		int x=blk[l],y=blk[r];
		if(blk[l]==blk[r]) {
			return qz2[x][r]-qz2[x][l-1];
		}
		if(x==y-1) {
			return qz2[y][r]+qz2[x][R(l)]-qz2[x][l-1];
		}
		db cout<<"lyb"<<x<<" "<<R(l)<<endl;
		int sum1=qz2[x][R(l)]-qz2[x][l-1];
		int sum2=qz1[y-1]-qz1[x];
		int sum3=qz2[y][R(r)]-qz2[y][r-1];
		db cout<<sum1<<" "<<sum2<<" "<<sum3<<endl;
		return sum1+sum2+sum3;
	}
}fk;
signed main(){
	//fil();	
	int n=read();
	fk.init();
	for(int i=1;i<=n;i++) {
		int x=read();
		fk.add(i,x);
	}
	int x=read(),y=read();
	cout<<fk.query(x,y)<<endl;
	return 0;
}


