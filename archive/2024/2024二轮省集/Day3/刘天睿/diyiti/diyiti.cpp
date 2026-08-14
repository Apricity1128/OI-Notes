#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("diyiti.in","r",stdin);
	freopen("diyiti.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=110;
int a[N];
map<int,int>mp;
set<int>st[N];
void dfs(int x) {
	for(int i=0;i<(1<<k);i++) {
		for(int j=1;j<=k;j++) {
			if((i&(1<<(j-1)))) {
				
			}	
		}
		
	}
}
int main() {
//	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		a[i]=read(),b[i]=a[i];
		mp[a[i]]++;
	}
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++) {
		if(mp[a[i]]>k) return printf("-1"),0;
	}
	dfs();
	return 0;
}

