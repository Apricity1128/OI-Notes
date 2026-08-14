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
const int N=5e5+50;
int vis[N];
vector<int>q;
void work() {
	int n=read(),m=read();
	for(int i=1;i<=3*n;i++) vis[i]=0;
	q.clear();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(!vis[u]&&!vis[v]) {
			vis[u]=vis[v]=1;
			q.push_back(i);
		}
	}
	if(q.size()>=n) {
		puts("Matching");
		for(int i=0;i<n;i++ ){
			cout<<q[i]<<" ";
		}
		putchar('\n');
		return ;
	}
	puts("IndSet");
	int cnt=0;
	for(int i=1;i<=3*n;i++) {
		if(!vis[i]) {
			cnt++;
			printf("%d ",i);	
			if(cnt==n) break;

		}
	}	printf("\n");
}
int main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}

