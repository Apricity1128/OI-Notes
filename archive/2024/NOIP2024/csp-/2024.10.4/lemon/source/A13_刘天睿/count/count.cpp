#include <bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define int long long
using namespace std;
inline int read() {
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
}
int dx[4]={0,1,0,-1},dy[4]={1,0,-1,0};
vector<pii>v;
int sum[5];
int mp[100][100];
int n,m,k,t;
set<pii>st;
bool corner(int x,int y) {
	if((x==1&&y==1)||(x==n&&y==m)||(x==1&&y==m)||(x==n&&y==1)) return 1;
	return 0;
}
bool border(int x,int y) {
	if(x==1||y==1||x==n||y==m) return 1;
	return 0; 
}
const int mod=1e9+7;
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int tot;
int work2() {
	tot--;
	int ans=(sum[4]*(tot-4)%mod+sum[3]*(tot-3+mod)%mod+sum[2]*(tot-2+mod)%mod+sum[1]*(tot-1+mod)%mod+sum[0]*tot%mod)%mod;
	tot++;
	return ans*ksm(2,mod-2)%mod;
}
void force() {
	for(int i=0;i<=n+1;i++) {
		for(int j=0;j<=m+1;j++) mp[i][j]=0;
	}
	for(int i=1;i<=t;i++) {
		int x=read(),y=read();
		mp[x][y]=1;
	}
	if(k==3) return puts("-1"),void();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			int x=i,y=j;
			if(mp[x][y]) continue;
			int cnt=0;
			for(int d=0;d<4;d++) {
				int nx=x+dx[d],ny=y+dy[d];
				if(nx<1||nx>n||ny<1||ny>m) continue;
				if(mp[nx][ny]) continue;
				cnt++;
			}
			sum[cnt]++;
		}
	} 
	int tot=(n*m%mod-t+mod)%mod-1;
	int ans=(sum[4]*(tot-4)%mod+sum[3]*(tot-3+mod)%mod+sum[2]*(tot-2+mod)%mod+sum[1]*(tot-1+mod)%mod+sum[0]*tot%mod)%mod;
	cout<<ans*ksm(2,mod-2)%mod<<endl;
}
int work3() {
//	cout<<tot<<endl;
	int t1=tot*(tot-1)%mod*(tot-2)%mod*ksm(6,mod-2)%mod;
	if(tot<=2) return 0;
	int tmp=(sum[4]*4%mod+sum[3]*3%mod+sum[2]*2%mod+sum[1]%mod)%mod*ksm(2,mod-2)%mod*(tot-2)%mod; //no order
	int abc=sum[4]*6%mod+sum[3]*3%mod+sum[2]*1%mod;
	return (t1-tmp+abc+mod)%mod;
}
void work() {
	n=read(),m=read(),k=read(),t=read();
	tot=(n*m%mod-t+mod)%mod;sum[0]=sum[1]=sum[2]=sum[3]=sum[4]=0;v.clear();st.clear();
	sum[4]=max(0ll,(n-2)*(m-2)%mod);
	sum[3]=max(0ll,((n-2)*2+(m-2)*2)%mod);
	if(n==1||m==1) {
		sum[4]=0;sum[3]=0;
		sum[1]=2;
		if(n==1) {
			sum[2]=m-2;
		}else {
			sum[2]=n-2;
		}
		if(n==1&&m==1) sum[1]=sum[2]=sum[3]=sum[4]=0,sum[0]=1;
	} else sum[2]=4;
	if(n<=20&&m<=20) return force(),void();
	for(int i=1;i<=t;i++) {
		int x=read(),y=read();
		if(corner(x,y)) {
			if(n!=1) sum[2]--;
			else sum[1]--;
		}
		else if(border(x,y)) {
			if(n!=1) sum[3]--;
			else sum[2]--;
		}
		else sum[4]--;
		st.insert(pii(x,y));
		for(int j=0;j<4;j++) {
			int nx=x+dx[j],ny=y+dy[j]; if(nx<1||nx>n||ny<1||ny>m) continue;
			v.push_back(pii(nx,ny));
		}
	}
	sort(v.begin(),v.end());
	v.erase(unique(v.begin(),v.end()),v.end());
	for(pii c:v) {
		int x=c.fi,y=c.se;
		if(st.find(c)!=st.end()) continue;
		if(corner(x,y)) if(n!=1) sum[2]--;
						else sum[1]--;
		else if(border(x,y)) if(n!=1) sum[3]--;
							else sum[2]--;
		else sum[4]--;
		int cnt=0;
		for(int i=0;i<4;i++) {
			int nx=x+dx[i],ny=y+dy[i];if(nx<1||nx>n||ny<1||ny>m) continue;
			if(st.find(pii(nx,ny))!=st.end()) continue;
			cnt++;
		}
		sum[cnt]++;
	}
	if(k==2) {
		printf("%lld\n",work2());
	}else{
		printf("%lld\n",work3());
	}
}
signed main() {
//	fil();
	int T=read();
	while(T--) work(); 
	return 0;
}

