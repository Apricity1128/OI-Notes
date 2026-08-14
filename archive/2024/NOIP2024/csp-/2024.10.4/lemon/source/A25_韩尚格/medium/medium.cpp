#include<iostream>
#include<queue>
#include<cstring>
using namespace std;
const int N=5e5+5,M=1e2+5;
int T,n,k;
int a[N],c[N],s[N];
int dp[M][M];
queue<pair<int,int> > q;
void bfs(){
	while(!q.empty()){
		pair<int,int> u=q.front();
		int x=u.first,y=u.second;
		q.pop();
		int ed=0;
		for(int l=1;l<=x;l++){
			if(c[l-1]) continue;
			if(ed) break;
			for(int r=y;r<=n;r++){
				if(c[r+1]) continue;
				if(ed) break;
				int d=y-x+1+s[x-1]-s[l-1]+s[r]-s[y],len=r-l+1;
				if(d*2>len){
					if(dp[l][r]>dp[x][y]+1){
						dp[l][r]=dp[x][y]+1;
						q.push(make_pair(l,r));
						if(l==1&&r==n) ed=1;
					}
				}
			}
		}
	}
	while(!q.empty()) q.pop();
}
int check(int x){
	for(int i=1;i<=n;i++){
		if(a[i]>=x) c[i]=1;
		else c[i]=0;
		s[i]=s[i-1]+c[i];
	}
	if(k==1) return s[n]*2>n;
	if(k>=50){
		int fl=0;
		for(int i=2;i<=n;i++){
			if(c[i]&&c[i-1]) fl=1;
			if(c[i]&&c[i-2]) fl=1;
		}
		return fl;
	}
	memset(dp,0x3f,sizeof(dp));
	for(int i=1;i<=n;i++){
		if(c[i]==1&&c[i-1]==0){
			int p=i;
			for(int j=i;j<=n;j++){
				if(!c[j]) break;
				p=j;
			}
			dp[i][p]=0;
			q.push(make_pair(i,p));
		}
	}
	bfs();
	return dp[1][n]<=k;
}
int main(){
	freopen("data.in","r",stdin);
	// freopen("medium.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++) cin>>a[i];
		int l=0,r=1e9;
		while(l<r){
			int mid=(l+r+1)>>1;
			if(check(mid)) l=mid;
			else r=mid-1;
		}
		cout<<l<<"\n";
	}
	return 0;
}
