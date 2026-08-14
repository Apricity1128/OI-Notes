#include <bits/stdc++.h>
#define int __int128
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
	freopen("ex_rain2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int inf=1e15;
const int N=1e5+500;
int cnts[N][30],add[N],del[N];
char s[N],t[N];
int a[30],b[30],c[30][30];
int dp[120][120][30];
int n,m,q;
void print(int x) {
	if(x<10) {
		putchar(x+'0');
		return ;
	}
	print(x/10);
	putchar('0'+x%10);
}
void work1() {
	
	while(q--) {
		int l1=read(),r1=read(),l2=read(),r2=read();
	
		for(int i=0;i<=n;i++) {
		for(int j=0;j<=m;j++) {
			for(int k=0;k<=26;k++) dp[i][j][k]=inf;
		}
	}
		for(int i=1;i<=26;i++) dp[l1-1][l2-1][i]=0;
		long long tmp=inf;
		for(int i=l1-1;i<=r1;i++) {
			for(int j=l2-1;j<=r2;j++) {	
//				print(i);cout<<" ";print(j);cout<<'\n';
//				cout<<i<<" "<<j<<endl;
				int _s=s[i]-'a'+1,_t=t[j]-'a'+1;
				for(int l=1;l<=26;l++) {
					if(s[i]==t[j]) {
						if(i>0&&j>0) dp[i][j][_s]=min(dp[i][j][_s],dp[i-1][j-1][l]);
					}
					if(j>0)dp[i][j][_t]=min(dp[i][j-1][l]+a[_t],dp[i][j][_t]);
					if(i>0)dp[i][j][_s]=min(dp[i-1][j][l]+a[_s],dp[i][j][_s]);
					if(j>0)dp[i][j][l]=min(dp[i][j-1][l]+b[_s],dp[i][j][l]);
					if(i>0)dp[i][j][l]=min(dp[i-1][j][l]+b[_t],dp[i][j][l]);
					if(i>0&&j>0)dp[i][j][_t]=min(dp[i-1][j-1][l]+c[_s][_t],dp[i][j][_t]);
					if(i>0&&j>0)dp[i][j][_s]=min(dp[i-1][j-1][l]+c[_t][_s],dp[i][j][_s]);
					
				}
			}
		}	
//		for(int i=l1-1;i<=r1;i++) {
//			for(int j=l2-1;j<=r2;j++) {
//				for(int k=1;k<=26;k++) if(dp[i][j][k]<inf) {
//					print(i);cout<<" ";print(j);cout<<" ";print(k);cout<<" ";print(dp[i][j][k]);cout<<'\n';
//				}
//			}
//		}
//			puts("?");

		for(int l=1;l<=26;l++) {
			if(dp[r1][r2][l]<inf) {
				long long cc=dp[r1][r2][l];
				tmp=min(tmp,cc);
			}
		}
		printf("%lld\n",tmp);
	}
}
void work2() {
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=26;j++) cnts[i][j]=cnts[i-1][j];
		cnts[i][s[i]-'a'+1]++;
		add[i]=add[i-1]+a[s[i]-'a'+1];
		del[i]=del[i-1]+b[s[i]-'a'+1];
		
	}
	for(int i=1;i<=q;i++) {
		int l1=read(),r1=read(),l2=read(),r2=read();
		int _c=t[l2]-'a'+1;
		int ans=inf;
		if(cnts[r1][_c]-cnts[l1-1][_c]) {
			ans=min(del[r1]-del[l1-1]-b[_c],add[r1]-add[l1-1]-a[_c]);
		} else{
			int mindel=inf,minadd=inf,mincos1=inf,mincos2=inf;
			for(int j=1;j<=26;j++) {
				if(cnts[r1][j]-cnts[l1-1][j]) {
					mindel=min(mindel,b[j]);
					minadd=min(minadd,a[j]);
					mincos1=min(mincos1,c[_c][j]);
					mincos2=min(mincos2,c[j][_c]);
				}
			}
			ans=min(mindel,min(minadd,min(mincos1,mincos2)))+min(del[r1]-del[l1-1]-b[_c],add[r1]-add[l1-1]-a[_c]);
		}
		if(ans>=inf) {
			puts("-1");
		}else{
			long long tmp=ans;
			printf("%lld\n",tmp);
		}
	}
}
signed main(){
//	fil();
	for(int i=1;i<=26;i++) {
		for(int j=1;j<=26;j++) {
			c[i][j]=read();
			if(c[i][j]==-1) c[i][j]=inf;
		}
	}
	for(int i=1;i<=26;i++) a[i]=read();
	for(int i=1;i<=26;i++) b[i]=read();
	for(int i=1;i<=26;i++) {
		if(a[i]==-1) a[i]=inf;
		if(b[i]==-1) b[i]=inf;
	}
	n=read(),m=read(),q=read();
	scanf("%s",s+1);
	scanf("%s",t+1);
	if(n<=100&&m<=100&&q<=100) {
		work1();
		return 0;
	}
	if(n==2) {
//		work3();
		return 0;
	}else{
		work2();
	}
	
	
	return 0;
}

