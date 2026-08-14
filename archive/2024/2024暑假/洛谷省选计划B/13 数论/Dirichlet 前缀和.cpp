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
const int N=2e7+500;
int p[N],prime[N]; 
#define uint unsigned int
uint seed;
inline uint getnext(){
	seed^=seed<<13;
	seed^=seed>>17;
	seed^=seed<<5;
	return seed;
}
uint a[N];
signed main(){
//	fil();
	int n=read(),cnt=0;
	int m=2e7+1;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) {
				break;
			}
		}
	}
	cin>>seed;
	for(int i=1;i<=n;i++) a[i]=getnext();
	for(int i=1;i<=cnt;i++) {
		for(int j=1;j<=n&&prime[i]*j<=n;j++) {
			a[prime[i]*j]+=a[j];
		}
	}
	uint ans=0;
	for(int i=1;i<=n;i++) ans=ans^a[i];

	cout<<ans<<endl;
	return 0;
}

