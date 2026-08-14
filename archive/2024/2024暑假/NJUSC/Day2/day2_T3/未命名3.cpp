#include <bits/stdc++.h>
using namespace std;

inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("sample3.in","r",stdin);
//	freopen("sample.out","w",stdout);
}
mt19937 mt(time(NULL));

int n,m;
const int N=2500;
char c[N][N];
int s[N][N],sum_lie[N];
int ans;
int calc(int x,int y,int h,int w) {
	if(x-h<0) x=h;
	if(y-w<0) y=w;
	return s[x+h][y+w]+s[x-h][y-w]-s[x-h][y+w]-s[x+h][y-w];
}
bool ce(int x) {
//	return 1;
	return (mt()%10)<(x);
}
int query(int x0,int y0,int x1,int y1) {
	return s[x1][y1]+s[x0-1][y0-1]-s[x0-1][y1]-s[x1][y0-1];
} 
void upd() {
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+(c[i][j]-'0');
			
		}
	}	
	ans=s[n][m];
}
int dx[4]={0,1,0,-1},dy[4]={1,0,-1,0};
int vis[N][N];
void dfs(int x,int y,int col) {
	vis[x][y]=col;
	for(int i=0;i<4;i++) {
		int nx=x+dx[i],ny=y+dy[i];
		if(nx>0&&ny>0&&nx<=n&&ny<=m&&!vis[nx][ny]&&c[nx][ny]=='0') dfs(nx,ny,col);
	}
}
void work() {
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",c[i]+1);
		for(int j=1;j<=m;j++) s[i][j]=0;
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+(c[i][j]-'0');
		}
	}
	for(int j=1;j<=m;j++) {
		for(int i=1;i<=n;i++) {
			if(query(i,j,i+5,j)>=4) 
				if(ce(8)) {
					for(int t=1;t<=5;t++) c[i+t-1][j+1]='1';
				} 
		}
	}
	for(int k=1;k<=5;k++) {
		for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(c[i-1][j]=='1'&&c[i][j-1]=='1') {
				if(ce(7)) c[i][j]='1'; 
			}
		}
	} 
	for(int i=n;i>=1;i--) {
		for(int j=m;j>=1;j--) {
			if(c[i+1][j]=='1'&&c[i][j+1]=='1') 
				if(ce(7)) c[i][j]='1';
		}
	}
	}		upd();

	for(int i=6;i<=n;i++) {
		for(int j=6;j<=m;j++) {
			if(calc(i,j,n/100+5,m/100+5)-calc(i,j,n/100,m/100)<=3) {
				for(int t=i-n/100+3;t<=i+n/100+3;t++) for(int p=j-m/100+3;p<=j+m/100+3;p++) c[t][p]='0';
			}
		}
	} 
	upd();
	for(int k=1;k<=5;k++) {
		for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(c[i-1][j]=='1'&&c[i][j-1]=='1') {
				if(ce(9)) c[i][j]='1'; 
			}
		}
	} 
	for(int i=n;i>=1;i--) {
		for(int j=m;j>=1;j--) {
			if(c[i+1][j]=='1'&&c[i][j+1]=='1') 
				if(ce(9)) c[i][j]='1';
			if(c[i+1][j]=='1'&&c[i][j-1]=='1')
				if(ce(8)) c[i][j]='1';
		}
		
	}
	}
	upd();
	
	
	
	
	
	//
	
	
	for(int k=1;k<=2;k++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				if(c[i-1][j]=='1'&&c[i][j-1]=='1') {
					if(ce(7)) c[i][j]='1'; 
				}
			}
		} 
		for(int i=n;i>=1;i--) {
			for(int j=m;j>=1;j--) {
				if(c[i+1][j]=='1'&&c[i][j+1]=='1') 
					if(ce(7)) c[i][j]='1';
				if(c[i+1][j]=='1'&&c[i][j-1]=='1')
					if(ce(7)) c[i][j]='1';
			}
			
		}
		for(int o=1;o<=3;o++) {
			
	
		for(int j=1;j<=m;j++) {
			for(int i=1;i<=n;i++) {
				if(query(i,j,i+5,j)>=5) 
					if(ce(9)) {
						for(int t=1;t<=5;t++) c[i+t-1][j+1]=c[i+t-1][j-1]='1';
					} 
				if(query(i,j,i,j+3)>=3) {
					if(ce(9)) for(int t=1;t<=3;t++) c[i+1][j+t-1]=c[i-1][j+t-1]='1';
				}
			}	
		}
		upd();	}
		
	}
	int cnt=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(!vis[i][j]&&c[i][j]=='0') dfs(i,j,++cnt);
		}
	}
	if(cnt>=3) {
		puts("2");return ;
	}
	else {
		for(int o=1;o<=10;o++) {
			
	
		for(int j=1;j<=m;j++) {
			for(int i=1;i<=n;i++) {
				if(query(i,j,i+3,j)>=3) 
					if(ce(9)) {
						for(int t=1;t<=3;t++) c[i+t-1][j+1]=c[i+t-1][j-1]='1';
					} 
				if(query(i,j,i,j+3)>=3) {
					if(ce(9)) for(int t=1;t<=3;t++) c[i+1][j+t-1]=c[i-1][j+t-1]='1';
				}
			}	
		}
		upd();	
		cnt=0;
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) vis[i][j]=0;
		}
		for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(!vis[i][j]&&c[i][j]=='0') dfs(i,j,++cnt);
		}
	}
		
		if(cnt>=3) {
			puts("2");return ;
		}
		}
	
	}
		
	puts("1");
	return ;
	
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=m;j++) 
//		if(c[i][j]=='0') sumh[i][j]=0;
//		else sumh[i][j]=sumh[i][j-1]+1;
//	}
//	
//	for(int j=1;j<=m;j++) {
//		for(int i=1;i<=n;i++) {
//			if(c[i][j]=='0') suml[i][j]=0;
//			else suml[i][j]=sumh[i][j-1]+1;
//			ansl=max(ansl,suml[i][j]);
//		}
//	}
	
}
void init() {
	for(int i=0;i<=n+10;i++) {
		for(int j=0;j<=m+10;j++) vis[i][j]=c[i][j]=s[i][j]=0;
	}
}
int main() {
	fil();
	int T=read();
	while(T--) init(),work();
	return 0;
}
