#include <bits/stdc++.h>
#define int long long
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
const int N=2e6+5;
int a[N];
int p[N],prime[N];
void work() {
	int n=read(),cnt=0;
	for(int i=1;i<=n;i++) a[i]=read();
	if(n==1) {
		cout<<a[1]<<"\n";
		return ;
	} 
	int ans=2;
	for(int i=1;i<=n;i++) {
		if(p[a[i]]==0) {
			cnt++;
			ans=a[i];
		}
	}
	if(cnt>=2) {
		puts("-1");
	}
	else if(cnt==0||ans==2) {
		puts("2");
	}else {
		int tag=0;
		for(int i=1;i<=n;i++) {
			if(a[i]!=ans) {
				if(a[i]>=ans*2) {
					tag=1;
				}else{
					puts("-1");return ;
				}
			}
		}
		if(tag==1) {
			cout<<ans<<"\n"; 
		}else{
			puts("-1");
		}
	}
}
int low[N];
signed main(){
	//fil();
	int m=1e6+500;
	int cnt=0;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i,low[i]=i;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			p[i*prime[j]]=1;
			if(i%prime[j]==0) {
				break;
			}
			low[i*prime[j]]=prime[j];
		}
	}
	int T=read();while(T--) work();
	return 0;
}


