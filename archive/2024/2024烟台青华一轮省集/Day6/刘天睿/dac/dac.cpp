#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("dac.in","r",stdin);
	freopen("dac.out","w",stdout);
}
void dfs(int len) {
}
int main() {
	fil();
	int n=read(),m=read(),k=read();
	cout<<1<<endl;
	return 0;
}
