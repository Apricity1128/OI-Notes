#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
const int N=105,mod=998244353;
//8.34-9:15 [8:59]
int n,k;
struct Ma{
	int a[N][N];
	Ma() {
		memset(a,0,sizeof a);
	}
	int *operator [] (int x) {
		return a[x];
	}
	//[1,f(i-1),...f(i-k),sum]-> [1,f(i),...f(i-k+1),sum]
	void init() {
		a[0][0]=1;
		a[0][1]=a[1][1]=a[2][1]=a[k][1]=1;
		for(int j=2;j<k+1;j++) {
			a[j-1][j]=1;
		}
		a[1][k+1]=1;
		a[k+1][k+1]=1;
	}
	void print(){
		for(int i=0;i<k+2;i++) {
			for(int j=0;j<k+2;j++) {
				cout<<a[i][j]<<" ";
			}
			cout<<endl;
		}
	}
	Ma operator * (Ma b) {
		Ma c;
		for(int i=0;i<k+2;i++) {
			for(int j=0;j<k+2;j++) {
				for(int t=0;t<k+2;t++) {
					c[i][j]=(c[i][j]+(a[i][t]*b[t][j]%mod))%mod;
				}
			}
		}
		return c;
	}
}m,chushi;
Ma ksm(Ma a,int b) {
	if(b==1) return a;
	Ma s=ksm(a,b/2);
	s=s*s;
	if(b&1) s=s*a;
	return s;
}
int f[N];
signed main(){
	fil();
	n=read(),k=read();
//	cout<<m[0][0];//	m.print();
//	if(n<=200) {
//		int sum=0;
//		for(int i=1;i<=n;i++) {
//			if(i==1) f[i]=1;
//			else if(i==2) f[i]=2;
//			else if(i<=k) f[i]=f[i-1]+f[i-2];
//			if(i>=k&&i>=2) f[i]=f[i-1]+f[i-2]+f[i-k]+1;
//			sum+=f[i];
//		}
//		cout<<sum<<endl;
//	}else{
		m.init();
		chushi[0][0]=1;
		Ma b=ksm(m,n);
		Ma ans;
		ans=chushi*b;
		cout<<(ans[0][1]%mod+ans[0][k+1]%mod)%mod<<endl;
//	}
	
	return 0;
}

