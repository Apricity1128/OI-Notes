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
const int N=5e5+5; 
int n,m;int cnt[N];
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		cnt[u]++,cnt[v]++;
	} 
	int cnt1=0,cnt2=0,mx=0;
	for(int i=1;i<=n;i++) {
		if(cnt[i]==1) cnt1++;
		if(cnt[i]==2) cnt2++;
		mx=max(mx,cnt[i]);
	}
	if(mx>=3&&mx==n-1&&cnt1==n-1) {
		puts("star topology");
	}else if(cnt2==n) {
		puts("ring topology");
	}else if(cnt1==2&&cnt2==n-2) {
		puts("bus topology");
	}else{
		puts("unknown topology");
	}
	return 0;
}

