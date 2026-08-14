#include<iostream>
#include<cstring>
#include<ctime>
#include<algorithm>
#define int long long
using namespace std;
const int N=1e5+5;
int a[N],cnt;
struct matrix{
	int a[2][2];
	void clear(){
		memset(a,0,sizeof(a));
	}
};
int x,y,n,m,mod,ans=1;
int phi(int x){
	int cnt=x,cur=x;
	for(int i=2;i*i<=x;i++){
		if(cur%i==0){
			while(cur%i==0) cur/=i;
			cnt=cnt*(i-1)/i;
		}
	}
	if(cur>1) cnt=cnt*(cur-1)/cur;
	return cnt;
}
matrix mult(matrix a,matrix b){
	matrix c;
	c.clear();
	for(int i=0;i<2;i++){
		for(int j=0;j<2;j++){
			for(int k=0;k<2;k++){
				c.a[i][j]=(c.a[i][j]+a.a[i][k]*b.a[k][j]%mod)%mod;
			}
		}
	}
	return c;
}
matrix ksm(matrix a,int b){
	if(b==1) return a;
	matrix ans=ksm(a,b/2);
	ans=mult(ans,ans);
	if(b&1) ans=mult(ans,a);
	return ans;
}
int KSM(int a,int b){
	if(b==0) return 1;
	int ans=KSM(a,b/2);
	ans=ans*ans%m;
	if(b&1) ans=ans*a%m;
	return ans;
}
matrix p,q;
signed main(){
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
	p.a[0][0]=p.a[0][1]=p.a[1][0]=1;
	cin>>x>>y>>n>>m;
	if(n==1){
		cout<<x<<"\n";
		return 0;
	}
	else if(n==2){
		cout<<y<<"\n";
		return 0;
	}
	mod=phi(m);
	q=ksm(p,n-2);
	int X=x,Y=y,c1,c2;
	for(int i=2;i<=x;i++){
		if(X%i==0){
			a[++cnt]=i;
			while(X%i==0) X/=i;
		}
	}
	for(int i=2;i<=y;i++){
		if(Y%i==0){
			a[++cnt]=i;
			while(Y%i==0) Y/=i;
		}
	}
	sort(a+1,a+cnt+1);
	int len=unique(a+1,a+cnt+1)-a-1;
	X=x,Y=y;
	for(int i=1;i<=len;i++){
		c1=c2=0;
		while(X%a[i]==0){
			X/=a[i];
			c1++;
		}
		while(Y%a[i]==0){
			Y/=a[i];
			c2++;
		}
		int pw=(c1*q.a[0][1]+c2*q.a[0][0])%mod+mod;
		ans=ans*KSM(a[i],pw)%m;
	}
	cout<<ans<<"\n";
	return 0;
}
