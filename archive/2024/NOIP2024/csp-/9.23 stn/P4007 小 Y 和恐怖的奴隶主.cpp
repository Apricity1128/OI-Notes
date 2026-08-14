#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int M=167;
const int mod=998244353;
struct mat{
	int a[M][M];
	mat() {
		memset(a,0,sizeof a);
	}
	int * operator [] (int x) {
		return a[x];
	}
	void init() {
		for(int i=0;i<M;i++) a[i][i]=1;
	} 
	mat operator * (mat b) {
		mat c;
		for(int k=0;k<M;k++) {
			for(int i=0;i<M;i++) {
				for(int j=0;j<M;j++) {
					c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j]%mod)%mod;
				} 
			}
		}
	}
}trans;
int k,n,m,tot,T;
pii id[505];
int mp[10][10];
mat kpow(mat a,int b) {
	if(b==1) return a;
	mat s=kpow(a,b/2);s=s*s;
	if(b%2==1) s=s*a;
	return s;
}
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int inv(int a) {
	return ksm(a,mod-2);
}
void init2() {
	tot=-1;
	for(int a=0;a<=k;a++) {
		for(int b=0;b<=k;b++) {
			if(a+b<=k) {
				id[++tot]=pii(a,b);mp[a][b]=tot;
			}
		}	
	}
//	cout<<tot<<endl;
	for(int i=1;i<=tot;i++) {
		int a=id[i].fi,b=id[i].se;
		//f[i][A][B]=f[i-1][A+1][B]\times \frac{A+1}{A+1+B+1}
		if(a!=0) {
			trans[i][mp[a-1][b]]=
		}
		if(a+b+1<=k) {
			int t1=mp[a+1][b];
			trans[t1][i]=(a+1)*inv(a+b+2)%mod;			
		}
		if(a-1>=0) {
			int t2=mp[a-1][b];
			trans[t2][i]=(b)*inv(a+b)%mod;
		}
		trans[i][i]=inv(a+b+1);
		trans[0][i]=inv(a+b+1);
	}	
}
struct tp{
	int a,b,c;
}id3[500];
int mp3[10][10][10];
void init3() {
	tot=-1; 
	for(int a=0;a<=k;a++) {
		for(int b=0;b<=k;b++) {
			for(int c=0;c<=k;c++) {
				if(a+b+c<=k) {
					id3[++tot]=tp{a,b,c};mp3[a][b][c]=tot;
				}
			}
		}
	}
	cout<<tot<<endl;
	for(int i=1;i<=tot;i++) {
		int a=id[i].fi,b=id[i].se;
		//f[i][A][B]=f[i-1][A+1][B]\times \frac{A+1}{A+1+B+1}
		if(a+b+1<=k) {
			int t1=mp[a+1][b];
			trans[t1][i]=(a+1)*inv(a+b+2)%mod;			
		}
		if(a-1>=0) {
			int t2=mp[a-1][b];
			trans[t2][i]=(b)*inv(a+b)%mod;
		}
	}
}
int main(){
//	fil();
	T=read(),m=read(),k=read();
	if(m==2) init2();
	if(m==3) init3();
	mat init;
	init[0][0]=1,init[]
	while(T--) {
		n=read();
		
	}
	return 0;
}

