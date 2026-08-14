#include<bits/stdc++.h>
using namespace std;
const int N=5e6+10;
int n,m,A;
int a[N];
int st[N][35];
long long sum;
long long ans;
long long aans;
long long f[N];
void ST(){
	int H=log2(n);
	for(int i=1;i<=n;i++)st[i][0]=a[i];
	for(int i=1;i<=H;i++){
		for(int j=1;j+(1<<i)-1<=n;j++){
			st[j][i]=max(st[j][i-1],st[j+(1<<(i-1))][i-1]);
		}
	}
}
int query(int l,int r){
	int H=log2(r-l+1);
	return max(st[l][H],st[r-(1<<H)+1][H]);
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%d%d%d",&n,&m,&A);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	ST();
	for(int i=1;i+m-1<=n;i++){
		sum+=query(i,i+m-1);
	}
	ans=sum+max(A,query(1,m-1));
	aans=ans;
	int p;
	for(p=0;p<m-1;p++){
		ans-=query(p+1,p+m);
		ans+=max(query(p+2,p+m),A);
		aans=max(aans,ans);
	}
	for(p=m-1;p+m<=n;p++){
		ans-=max(query(p-m+2,p),A);
		ans-=query(p+1,p+m);
		ans+=max(query(p+2,p+m),A);
		ans+=query(p-m+2,p+1);
		aans=max(aans,ans);
	}
	for(p=n-m+1;p<n;p++){
		ans-=max(query(p-m+2,p),A);
		ans+=query(p-m+2,p+1);
		aans=max(aans,ans);
	}
	cout<<aans;
	//10 4 8 78 23 34 39 17 97 6 68 81 84 
	return 0;
}
