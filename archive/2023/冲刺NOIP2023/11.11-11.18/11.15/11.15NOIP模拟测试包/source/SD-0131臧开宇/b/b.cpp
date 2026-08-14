#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#define N 500010
#define inf 0x3f3f3f3f
using namespace std;
template<typename T>
inline void read(T &x){
	int f=1;x=0;
	char cc=getchar();
	while(cc<'0'||cc>'9'){if(cc=='-')f=0;cc=getchar();}
	while(cc>='0'&&cc<='9'){x=(x<<3)+(x<<1)+(cc^48);cc=getchar();}
	if(!f)x=-x;
}
long long X,Y,n,MOD,pMOD;
int fac[N],tot;
struct mtx{
	long long a[3][3];
	mtx operator *(mtx b){
		mtx C;
		memset(C.a,0,sizeof(C.a));
		for(int k=1;k<3;k++){
			for(int i=1;i<3;i++){
				for(int j=1;j<3;j++)C.a[i][j]=(C.a[i][j]+a[i][k]*b.a[k][j]%pMOD)%pMOD;
			}
		}
		return C;
	}
}A;
mtx qpow(mtx a,long long x){
	if(x==1)return a;
	mtx t=qpow(a,x/2);
	if(x&1)return t*t*a;
	return t*t;
}
long long Qpow(long long a,long long x){
	if(x==1)return a;
	long long t=Qpow(a,x/2);
	if(x&1)return t*t%MOD*a%MOD;
	return t*t%MOD;
}
int main(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
	read(X),read(Y),read(n),read(MOD);
	if(n<=2000000){
		long long t;
		for(int i=1;i<=n-2;i++)t=X,X=Y,Y=t*Y%MOD;
		if(n==1)printf("%lld",X%MOD);
		else printf("%lld",Y%MOD);
		return 0;
	}
	long long t=MOD;
	for(int i=2;i*i<=t;i++){
		if(t%i==0)fac[++tot]=i;
		while(t%i==0)t/=i;
	}
	if(t>1)fac[++tot]=t;
	pMOD=MOD; 
	for(int i=1;i<=tot;i++){
		pMOD=pMOD/fac[i]*(fac[i]-1);
	}
	A.a[1][1]=A.a[1][2]=A.a[2][1]=1;A.a[2][2]=0;
	mtx px=qpow(A,n-4),py=px*A;
	printf("%lld",Qpow(X,px.a[1][1]+px.a[2][1])*Qpow(Y,py.a[1][1]+py.a[2][1])%MOD);
	return 0;
}

