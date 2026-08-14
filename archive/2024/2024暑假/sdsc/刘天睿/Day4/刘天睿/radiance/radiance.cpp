#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("radiance.in","r",stdin);
	freopen("radiance.out","w",stdout);
}
const int N=300;
int cntl[N][N],cntr[N][N],f[N][N];
int n,m,a[N][N],sum;
char c[N][N];
//void work1() {
//	int ans=0;
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=m;j++) {
//			if(i==1) {
//				for(int k=j;k<=m;k++) {
//					if(cnt1[1][k]-cnt1[1][j-1]==(k-j+1)) {
//						ans+=(f[i][k+1]+f[i+1][j]+g[i][j-1]);
//					}
//				}
//				for(int k=j;k<=m;k++) {
//					if(cnt1[1][k]-cnt1[1][j-1]+cnt1[2][k]-cnt1[2][j-1]==2*(k-j+1)) {
//						ans+=(f[i][k+1]+g[i][j-1]);
//					}
//				}
//			} else {
//				for(int k=j;k<=m;k++) {
//					if(cnt1[2][k]-cnt1[2][j-1]==k-j+1) {
//						ans+=(f[i][k+1]+g[1][j-1]);
//					}
//				}
//			}
//		}
//	}
//}
namespace sub0 {
	int s[12][12];
	int calc(int x1,int y1,int x2,int y2) {
		int res=s[x2][y2]+s[x1-1][y1-1]-s[x2][y1-1]-s[x1-1][y2];
		return (res>1&&(res==(x2-x1+1)*(y2-y1+1)));
	}
	void work() {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				s[i][j]=s[i][j-1]+s[i-1][j]-s[i-1][j-1]+a[i][j];
			}
		}
		int ans=0;
		for(int x1=1;x1<=n;x1++) {
			for(int y1=1;y1<=m;y1++) {
				for(int x2=x1;x2<=n;x2++) {
					for(int y2=y1;y2<=m;y2++) {
						for(int x3=1;x3<=n;x3++) {
							for(int y3=1;y3<=m;y3++) {
								for(int x4=x3;x4<=n;x4++) {
									for(int y4=y3;y4<=m;y4++) {
										if(calc(x3,y3,x4,y4)&&calc(x1,y1,x2,y2)) {
											if((x3<=x2&&y3<=y2)&&(x1<=x4&&y1<=y4)) {
												continue;
											}else{
												ans++;
											}
											
										}
									}
								}
							}
						}
					}
				}
			}
		}
		cout<<ans/2<<endl;
	}
}
int main() {
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",c[i]+1);
		for(int j=1;j<=m;j++) a[i][j]=c[i][j]-'0';
	}
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=m;j++) {
//			for(int k=j+1;k<=m;k++) {
//				if(a[i][k]==0) break;
//				cntr[i][j]++;
//			}
//			for(int k=j-1;k>=1;k--) {
//				if(a[i][k]==0) break;
//				cntl[i][j]++;
//			}
//		}
//	}
//	//求全局 
//	int ans=0;
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=m;j++) {
//			int str=1e9,stl=1e9;
//			int res=0;
//			for(int k=i;k<=n;k++) {
//				if(a[k][j]==0) break;
//				str=min(str,cntr[k][j]+1);
//				res+=str;
//				stl=min(stl,cntl[k][j]+1);
//				res+=stl;
//			}
//			str=stl=1e9;
//			for(int k=i;k>=1;k--) {
//				
//				if(a[k][j]==0) break;
//				str=min(str,cntr[k][j]+1);
//				res+=str;
//				stl=min(stl,cntl[k][j]+1);
//				res+=stl;
//			}
//			f[i][j]=res;
//			ans+=res;
//		}
//	}
	sub0::work();
	if(n==2) {
//		work1();
	}
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=m;j++) {			
//		}
//	} 
	return 0;
}
