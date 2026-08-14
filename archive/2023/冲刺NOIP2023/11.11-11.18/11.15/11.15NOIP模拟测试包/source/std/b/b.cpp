#include<cstdio>
#include<iostream>
#include<cstring>
#define LL long  long
using namespace std;
struct Matrix{
	LL a[3][3];
};
Matrix A;
LL a,b,n,m,MD;
Matrix operator *(const Matrix &A,const Matrix &B){
	Matrix C;
	memset(C.a,0,sizeof(C.a));
	for(int i=1;i<=2;i++)
		for(int j=1;j<=2;j++)
			for(int k=1;k<=2;k++)
				C.a[i][j]=(C.a[i][j]+A.a[i][k]*B.a[k][j]%MD)%MD;
	return C;
}
Matrix Fast(Matrix A,LL k){
	Matrix S=A;
	k--;
	while(k){
		if(k&1) S=S*A;
		A=A*A;
		k=k>>1;
	}
	return S;
}
LL fast(LL a,LL n){
	LL s=1;
	while(n){
		if(n&1)s=s*a%m;
		a=a*a%m;
		n>>=1;
	}
	return s;
}
LL  phi(LL  n){
	LL ans=n;
	for(LL i=2;i*i<=n;i++){
		if(n%i==0){
			ans=ans/i*(i-1);
			while(n%i==0)n=n/i;
		}
	}
	if(n>1)	ans=ans/n*(n-1);//最后剩下一个质数 n=7 ,34
	return ans;
}
int main(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
	cin>>a>>b>>n>>m;
	if(n==1)cout<<a%m<<endl;
	else if(n==2)cout<<b%m<<endl;
	else if(n==3)cout<<(a*b%m)<<endl;
	else{
		MD=phi(m);
		A.a[1][1]=A.a[2][1]=A.a[1][2]=1;A.a[2][2]=0;
		Matrix S=Fast(A,n-3);
		long long f1=fast(a,(S.a[1][2]+S.a[2][2])%MD+MD)%m;
		f1=f1*(fast(b,(S.a[1][1]+S.a[2][1])%MD+MD))%m;
		printf("%lld\n",f1);
	}
	return 0;
}
