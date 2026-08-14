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
const int N=1e6+5;
int a[N],cnt[N],id[N];
int n,mx,res;
void dfs(int x) {
	if(x==n+1) {
		int ans=0;
		for(int i=1;i<=n;i++) {
			if(cnt[id[i]]==1) ans=max(ans,a[i]);
			else 
			for(int j=i+1;j<=n;j++) {
				if(id[i]==id[j]) {
					ans=max(ans,a[i]^a[j]);
				}
			}
		}
		res=min(res,ans);
		return ;
	}
	for(int i=1;i<=n;i++) {
		if(cnt[i]<=1) {
			id[x]=i;
			cnt[i]++;
			dfs(x+1);
			cnt[i]--;
		}
	}
}
int main(){
//	fil();
	n=read(),mx=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
		if(n>10) cnt[a[i]]++;
		mx=max(mx,a[i]);
	}
	if(n<=10) {
		res=2e9;
		dfs(1);
		cout<<res<<endl;
		return 0;
	}
	if(mx<=2) {
		cout<<mx<<endl;
	}else{
		if(cnt[3]==cnt[2]) {
			puts("1");return 0;
		}
		if(cnt[3]<=cnt[1]+cnt[2]) {
			puts("2");return 0;
		}else{
			puts("3");return 0;
		}
	}
	return 0;
}

