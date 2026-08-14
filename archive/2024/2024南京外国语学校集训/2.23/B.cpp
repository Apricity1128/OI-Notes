#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
struct node{
	int a,x;
}s[N];
bool cmp(node a,node b) {
	return a.x<b.x;
}
void work() {
	int n=read(),k=read();
	for(int i=1;i<=n;i++) s[i].a=read();
	for(int i=1;i<=n;i++) s[i].x=abs(read());
	s[n+1].x=1e9;
	sort(s+1,s+1+n,cmp);
	int head=1;
	for(int i=1;i<=n;i++) {
		int t=k;
		for(int j=head;j<=n;j++) {
			if(t) {
				int o=min(t,s[j].a);
				s[j].a-=o;t-=o;
				if(s[j].a==0) head++;
			}else{
				break;
			}
		}
		if(i>=s[head].x) {
			puts("NO");return ;
		}
	}
	puts("YES");return ;
}
signed main(){
	//fil();
	int t=read();
	while(t--) {
		work();
	}
	return 0;
}

