#include <bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h*10)+(c^48),c=getchar();
	return h*tag; 
}
const int N=3e5+500;
int n,m;
int d[N],d1[N];
vector<int>s[N];
void bfs(int st) {
	queue<int>q;
	memset(d,0x3f,sizeof d);
	d[st]=0;q.push(st);
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(int y:s[x]) {
			if(d[y]>d[x]+1) q.push(y),d[y]=d[x]+1;
		}
	}
}
signed main() {
	memset(d,0x3f,sizeof d);
	cout<<d[0]<<" "<<d[0]+d[1]<<" "<<d[0]+d[1]+d[2]<<endl;	
	return 0;
}
