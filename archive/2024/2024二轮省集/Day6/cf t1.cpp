#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e5+505;
int d2[10][N],d1[10][10];
int vis[N];
int n;
vector<int>s[N];
void bfs(int id) {
	deque<int>q;
	memset(vis,0,sizeof vis);
	memset(d2[id],0x3f,sizeof d2[id]);
	q.push_back(id*2-1+n);
	d2[id][2*id-1+n]=0;
	vis[id*2-1+n]=1;
	while(!q.empty()) {
		int x=q.front();q.pop_front();
		for(int y:s[x]) {
			if(!vis[y]) {
//				cout<<x<<" "<<y<<endl;
				if(min(x,y)<=n&&max(x,y)>n) d2[id][y]=d2[id][x];
				else d2[id][y]=d2[id][x]+1;
				vis[y]=1;
				if(min(x,y)<=n&&max(x,y)>n) q.push_front(y);
				else q.push_back(y);
			}
		}
	} 
}
char c[N];
int sol(int x) {
	int res=0;
	for(int i=1;i<=8;i++) {
		if(d1[c[x]][i]==d2[x][i]-1) res+=(1<<i-1);
	}
	return res;
} 
void chkmax(pii &a,pii b) {
	if(b.fi>a.fi) {
		a=b;
	}else if(b.fi==a.fi) a.se+=b.se;
}
vector<int>vec[N];
int ct[100][N];
int main() {
//	fil();
	n=read();
	scanf("%s",c+1);
	for(int i=1;i<=n;i++) {
		vec[c[i]-'a'+1].push_back(i);c[i]=c[i]-'a'+1;
		if(i>1) s[i].push_back(i-1),s[i-1].push_back(i);
		if(i<n) s[i].push_back(i+1),s[i+1].push_back(i);
	}
	int cnt=n;
//	memset(d2,0x3f,sizeof dp);
	for(int i=1;i<=8;i++) {
		++cnt;
		for(int y:vec[i]) s[cnt].push_back(y),s[y].push_back(cnt+1);
		//n+1:down,n+2:up
		//2i-1:down,2i:up 
		++cnt;
		s[cnt].push_back(cnt-1);
	}
	for(int i=1;i<=8;i++) {
		bfs(i);
		for(int j=1;j<=8;j++) {
			if(i==j) d1[i][j]=0;
			else d1[i][j]=d2[i][i*2+n];
		}
	}
	//input d1:
	for(int i=1;i<=8;i++) {
		for(int j=1;j<=n;j++) printf("%d ",d2[i][j]);
		printf("\n");
	}
	int B=16;
	pii res=pii(0,0);
	for(int i=2;i<=n;i++) {
		int ans=1e9; 
		for(int j=max(1,i-B+1);j<=i-1;j++) {		
			ans=min(ans,abs(i-j));
			for(int k=1;k<=8;k++) {
				if(vec[k].size()==0) continue;
				ans=min(ans,d2[k][i]+d2[k][j]+1);
			} 
			chkmax(res,pii(ans,1));
		}
		if(i>16) {
			ct[c[i-16]][sol(i-16)]++;
			for(int j=1;j<=8;j++) {
				for(int S=0;S<(1<<8);S++) {
					if(!ct[j][S]) continue;
					int ans=1e9;
					for(int k=1;k<=8;k++) {
						ans=min(ans,d1[j][k]+((S>>j-1)&1)+d2[k][i]+1);
					}
					chkmax(res,pii(ans,ct[j][S]));
				}
			}
		}
	}
	cout<<res.fi<<" "<<res.se<<endl;
	return 0;
}
