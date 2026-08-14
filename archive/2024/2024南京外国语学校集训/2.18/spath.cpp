#include <bits/stdc++.h>
#define ll long long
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
	freopen("spath.in","r",stdin);
	freopen("spath.out","w",stdout);
}
const int N=555;
struct node{
	int x,y,typ;
};
int d[N][N][4][4];
ll s[N][N][4][4];
const ll mod=998244353;
void bfs(int c) {
	d[0][0][c][c]=0;s[0][0][c][c]=1;
	queue<node>q;
	q.push(node{0,0,c});
	while(!q.empty()) {
		node u=q.front();q.pop();
		for(int i=0;i<4;i++) {
			if(u.x+1>=500) break; 
			if(d[u.x+1][u.y][i][c]>d[u.x][u.y][u.typ][c]+1) {			q.push(node{u.x+1,u.y,i});

				d[u.x+1][u.y][u.typ][c]=d[u.x][u.y][u.typ][c]+1;
				(s[u.x+1][u.y][u.typ][c]+=s[u.x][u.y][u.typ][c])%=mod;
			}
		}
		for(int i=0;i<4;i++) {
			if(u.y+1>=500) break;
			if(d[u.x][u.y+1][i][c]>=d[u.x][u.y][u.typ][c]+1) {			q.push(node{u.x,u.y+1,i});
				d[u.x][u.y+1][u.typ][c]=d[u.x][u.y][u.typ][c]+1;
				(s[u.x][u.y+1][u.typ][c]+=s[u.x][u.y][u.typ][c])%=mod;
			}	
		}
	}
}

void work() {
	int a=read(),b=read(),c=read(),d=read();
}
int main(){
	//fil();
	memset(d,0x3f,sizeof d);
	for(int i=0;i<=3;i++)bfs(i);
	int T=read();
	for(int i=1;i<=T;i++){
		int a=read(),b=read(),c=read(),dd=read();
		printf("%d %lld\n",d[a][b][dd][c],s[a][b][dd][c]);
	}
	
	return 0;
}

