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
	freopen("board.in","r",stdin);
	freopen("board.out","w",stdout);
}
const int N=17,inf=1e9+10;
char s[N][N]; 
int dx[4]={0,1,-1,0},dy[4]={1,0,0,-1};
int n,m;
int a[N],b[N];
int judge(int x,int y) {
	if(x<0||x>=n||y<0||y>=m) return 0;
	return 1;
}
void init() {
	for(int i=1;i<=n;i++) {
		b[i-1]=a[i-1];
	}
}
void print(int x) {
	for(int j=0;j<m;j++) {
		cout<<((x>>j)&1);
	}
	cout<<endl;
}
int work(int S,int T) {
	int sum=0,tag1=0,tag2=0,tot=0;
	for(int j=0;j<m;j++) {
		if(T&1<<j) {
			if(j>0) b[0]^=(1<<j-1);
			if(j<m-1)b[0]^=(1<<j+1);
			b[0+1]^=(1<<j);
			if((S&1<<j)) {
				b[0]^=(1<<j);
			}
			sum++;
		}
	}
	int U=(1<<m)-1;
	for(int i=1;i<n;i++) {
		tag1=0,tag2=0;
		if(!((S&b[i-1])&&((~S)&b[i-1])!=0) ) {
			sum+=__builtin_popcount(b[i-1]);
			b[i]^=((b[i-1]<<1)&U);
			b[i]^=(b[i-1]>>1); 
			b[i]^=(b[i-1]&S);
			b[i+1]^=(b[i-1]);
			b[i-1]^=b[i-1]; 
		}else{
			return inf;
		}
	}
	if(__builtin_popcount(b[n-1])==0) {
		return sum;
	}else{
		return inf;
	}
}
int main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s[i]+1);
		for(int j=1;j<=m;j++) {
			if(s[i][j]=='W'){
				a[i-1]|=(1<<j-1);
			} 
		}
	}
	init();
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
