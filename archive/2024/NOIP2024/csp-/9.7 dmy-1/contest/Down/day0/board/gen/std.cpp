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
int a[N],b[N];
int judge(int x,int y) {
	if(x<0||x>=n||y<0||y>=m) return 0;
	return 1;
}
//void cao1(int x,int y,int typ) {
//	for(int i=0;i<4;i++) {
//		int nx=x+dx[i],ny=y+dy[i];
//		if(!judge(nx,ny)) continue;
//		a[nx][ny]^=1;
//	}
//	if(typ==2) a[x][y]^=1;  
//	return ;
//}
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
//	for(int j=0;j<n;j++) 
//				print(b[j]);
//			cout<<endl;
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
//	print(S);
//	print(b[0]);
//	print(b[1]);
//	cout<<endl;
//	cout<<sum<<endl;
	int U=(1<<m)-1;
	for(int i=1;i<n;i++) {
		tag1=0,tag2=0;
		if(!((S&b[i-1])&&((~S)&b[i-1])!=0) ) {
			sum+=__builtin_popcount(b[i-1]);
//			cout<<"before:"<<i<<" "<<b[i]<<" "<<b[i-1]<<" "<<S<<endl;
			b[i]^=((b[i-1]<<1)&U);
			b[i]^=(b[i-1]>>1); 
			b[i]^=(b[i-1]&S);
			b[i+1]^=(b[i-1]);			b[i-1]^=b[i-1]; 

//			for(int j=0;j<n;j++) 
//				print(b[j]);
//			cout<<endl;
		}else{
			return inf;
		}
//		for(int j=0;j<m;j++) {
//			
//			if(a[i-1][j]==1) {
//				if((S&1<<j)) {
//					cao1(i,j,2);
//					tag2=1;
//				}else{
//					cao1(i,j,1);
//					tag1=1;
//				}
//				sum++;
//			}
//				if(tag1+tag2==2) {
//					break;
//				}
//			}				
//		}
//		if(tag1+tag2==2) {
//			break;
//		}
	}
	if(__builtin_popcount(b[n-1])==0) {
		return sum;
	}else{
//		puts("WHY");
		return inf;
	}
//	for(int j=0;j<m;j++) tot|=a[n-1][j];
//	if(tag1+tag2!=2&&(tot==0)) {
//		return sum;
//	}else{
//		return inf;
//	}
}
int main(){
//	fil();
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
//	work(7,4);return 0;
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
