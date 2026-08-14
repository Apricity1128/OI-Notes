#include<cstdio>
#include<iostream>
#include<cstring>
using namespace std;
const int N=81;
struct Matrix{
	int a[N][N];
}A,B;
int a[N];
int n,s,m;
long long k;
Matrix operator *(Matrix A,Matrix B){
	Matrix C;
	memset(C.a,0,sizeof(C.a));
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			for(int k=1;k<=n;k++)C.a[i][j]+=A.a[i][k]*B.a[k][j];
	return C;
}
Matrix Fast(Matrix A,long long n){
	Matrix C=A;
	n--;
	while(n){
		if(n&1)C=C*A;
		A=A*A;
		n>>=1;
	}
	return C;
}
int main(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	scanf("%d%d%d%lld",&n,&s,&m,&k);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)A.a[i][i]=1;
	swap(A.a[s][s],A.a[m][s]);swap(A.a[m][m],A.a[s][m]);
	for(int i=2;i<=n;i++)B.a[i][i-1]=1;
	B.a[1][n]=1;
	A=A*B;
	A=Fast(A,k);
	for(int i=1;i<=n;i++){
		int s=0;
		for(int j=1;j<=n;j++)s+=a[j]*A.a[j][i];
		printf("%d ",s);
	}
	return 0;
}
