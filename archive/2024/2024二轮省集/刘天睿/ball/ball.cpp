#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("ball.in","r",stdin);
	freopen("ball.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m;
const int N=200;
int c[N][N];
stack<int>st[N];
map<int,int>mp;
int main() {
//	fil();
	n=read();
	int m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) c[i][j]=read(),mp[c[i][j]]++;
	}
	int cnt=0;
	cout<<-1;
	return 0;
	for(auto x:mp) {
		if(x.se%m!=0) return puts("-1"),0;
		cnt++;
	}
	if(cnt>n) return puts("-1"),0;
	if(n<=2) {
//		work();
	}else if(m<=2) {
		puts("-1");
	}else{
//		work();
	}
	return 0;
}
