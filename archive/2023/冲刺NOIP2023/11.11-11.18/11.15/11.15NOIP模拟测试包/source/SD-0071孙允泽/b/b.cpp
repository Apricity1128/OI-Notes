#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#include<algorithm>
#define int long long
using namespace std;
inline int read(){
	int x=0; char ch=getchar();
	while(ch<'0'||ch>'9') ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}
const int N=3;
struct Matrix{
	int a[N][N];
};
int x,y,n,mod;
int phi;
int p;
int chk=0;
Matrix operator *(Matrix a,Matrix b){
	Matrix c;
	for(int i=1;i<=2;i++){
		for(int j=1;j<=2;j++){
			int sum=0;
			for(int k=1;k<=2;k++){
				if(a.a[i][k]*b.a[k][j]>=phi) chk=1;
				if(sum+a.a[i][k]*b.a[k][j]>=phi) chk=1;
				sum=(sum+a.a[i][k]*b.a[k][j]%phi)%phi;
			}
			c.a[i][j]=sum;
		}
	}
	return c;
}
inline Matrix ksm(Matrix a,int b){
	Matrix ans=a;
	b--;
	while(b){
		if(b&1) ans=(ans*a);
		a=(a*a);
		b>>=1;
	}
	return ans;
}
inline int ksm(int a,int b){
	int ans=1%mod;
	while(b){
		if(b&1) ans=(ans*a)%mod;
		a=(a*a)%mod;
		b>>=1;
	}
	return ans; 
}
void work(){
	int sum=mod;
	phi=mod;
	for(int i=2;i*i<=sum;i++){
		if(sum%i) continue ;
		phi=phi/i*(i-1);
		while(sum%i==0) sum/=i;
	}
	if(sum>1) phi=phi/sum*(sum-1); 
}
inline int solve(int x,int op){
	chk=0;
	Matrix a;
	a.a[1][1]=a.a[1][2]=a.a[2][1]=1;
	a.a[2][2]=0;
	phi=p;
	a=ksm(a,n-2);
	if(__gcd(x,mod)==1){
		return ksm(x,a.a[op][1]);
	}
	else{
		if(!chk) return ksm(x,a.a[op][1]);
		else return ksm(x,a.a[op][1]+p);
	}
}
void file(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
}
signed main(){
	file();
	x=read(); y=read(); n=read(); mod=read();
	work();
	p=phi;
	if(n==1){
		cout<<x<<'\n';
		return 0;
	}
	if(n==2){
		cout<<y<<'\n';
		return 0;
	}
	int ans=solve(y,1)*solve(x,2)%mod;
	cout<<ans<<'\n';
	return 0;
}
