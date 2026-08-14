#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //精髓读入
    }
    return *begin++;   //返回读入 
}
//#define getchar getc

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
const int N=1e3+100;
int a[N][N];//,s[N]
int d[N][N];
#define pii pair<int,int>
void work() {
	int n=read(),m=read();
	for(int i=0;i<n;i++) {
		for(int j=0;j<m;j++) {
			a[i][j]=read();
			d[i][j]=1e9+10;
		}
	}
	queue<pii>q;
	q.push(pii(0,0));
	d[0][0]=0;
	int mod=n,ans=1e9;
	while(!q.empty()) {
		#define fi first
		#define se second
		int x=q.front().fi%mod,y=q.front().se;q.pop();
		if(y==m-1) {
			int endy=(x-(d[x][y]%mod)+mod*10)%mod;
			ans=min(ans,d[x][y]+min(abs(n-1-endy),abs(endy+1)));
		}
		//ups:
		int nx=((x+1)%mod);
		if(a[nx][y]==0&&a[(nx+1)%mod][y]==0) {
			if(d[(nx+1)%mod][y]>d[x][y]+1) {
				d[(nx+1)%mod][y]=d[x][y]+1;
				q.push(pii((nx+1)%mod,y));
			}
		}
		//right
		nx=((x+1)%mod);int ny=y+1;
		if(ny<m) 
		if(a[nx][ny]==0) {
			if(d[nx][ny]>d[x][y]+1) {
				d[nx][ny]=d[x][y]+1;
				q.push(pii(nx,ny));
			}
		}
	}
	if(ans>=9e8) puts("-1");
	else cout<<ans<<endl;
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}

