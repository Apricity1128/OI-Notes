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
const int N=17,inf=1e9+10;
char s[N][N]; 
int dx[4]={0,1,-1,0},dy[4]={1,0,0,-1};
int n,m;
int a[N][N];
int judge(int x,int y) {
	if(x<0||x>=n||y<0||y>=m) return 0;
	return 1;
}
void cao1(int x,int y,int typ) {
	for(int i=0;i<4;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(!judge(nx,ny)) continue;
		a[nx][ny]^=1;
	}
	if(typ==2) a[x][y]^=1;  
	return ;
}
void init() {
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(s[i][j]=='W') a[i-1][j-1]=1;
			else a[i-1][j-1]=0;
		}
	}
}
int work(int S,int T) {
	int sum=0,tag1=0,tag2=0,tot=0;
	for(int i=0;i<n;i++) {
		tag1=0,tag2=0;
		for(int j=0;j<m;j++) {
			if(i==0) {
				if(T&1<<j) {
					cao1(i,j,(S&1<<j)?2:1);
					sum++;
				}
			}else{
				if(a[i-1][j]==1) {
					if((S&1<<j)) {
						cao1(i,j,2);
						if(S==7&&T==4)cout<<i<<" "<<j<<" 2"<<endl;
						tag2=1;
					}else{
						if(S==7&&T==4)cout<<i<<" "<<j<<" 1\n";
						cao1(i,j,1);
						tag1=1;
					}
					sum++;
				}
				if(tag1+tag2==2) {
					break;
				}
			}				
		}
//		if(i==0) {
//			for(int j=0;j<m;j++) cout<<a[0][j];
//			cout<<endl;
//			cout<<sum<<endl;
//		}
		if(tag1+tag2==2) {
			break;
		}
	}
	for(int j=0;j<m;j++) tot|=a[n-1][j];
	if(tag1+tag2!=2&&(tot==0)) {
		if(sum==4) {
			cout<<S<<" "<<T<<endl;
		}
		return sum;
	}else{
		return inf;
	}
}
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s[i]+1);
		for(int j=1;j<=m;j++) {
			if(s[i][j]=='W') a[i-1][j-1]=1;
			else a[i-1][j-1]=0;
		}
	}
	int p=(1<<m)-1,ans=inf;	
	for(int S=0;S<=p;S++) {
		init();
		ans=min(ans,work(S,0));
		for(int T=S;T;T=(T-1)&S) {
			init();
			//all 1
			ans=min(ans,work(S,T));			
		}
		for(int T=(S^p);T;T=(T-1)&(S^p)) {
			init();
			ans=min(ans,work(S,T));
		}
	}
	if(ans<inf-10)
		cout<<ans<<endl; 
	else puts("-1");
	return 0;
}
