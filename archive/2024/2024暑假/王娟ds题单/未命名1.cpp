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
int a[110],cnt[110];
void work() {
	int n=read();
	for(int i=2;i<=n;i++) {
		cout<<"? "<<1<<" "<<i<<endl;
		int x=read();
		res[1][i]=x;
	}
	for(int i=1;i<=n;i++) {
		if(res[1][i]==1) {
			s[1].push_back(i);
			for(int j=1;j<=n;j++) {
				if(res[1][j]==i) vec.push_back(j);
			}
			for(int x:vec) {
				cout<<"? "<<i<<" "<<x<<endl;
				int y=read();
				if(y==i) s[i].push_back(x);
				else s[y].push_back(x),dfs(x);
			}
			
		}
	}
}
int main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}

