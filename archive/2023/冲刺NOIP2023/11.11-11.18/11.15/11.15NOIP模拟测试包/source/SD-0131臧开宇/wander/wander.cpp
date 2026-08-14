#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#define N 510
#define M 125125
#define eps 1e-7
#define inf 0x3f3f3f3f
using namespace std;
template<typename T>
inline void read(T &x){
	int f=1;x=0;
	char cc=getchar();
	while(cc<'0'||cc>'9'){if(cc=='-')f=0;cc=getchar();}
	while(cc>='0'&&cc<='9'){x=(x<<3)+(x<<1)+(cc^48);cc=getchar();}
	if(!f)x=-x;
}
int n,m;
int u[M],v[M],d[N],mp[N][N];
double a[N][N],c[M],ans;
int main(){
	freopen("wander.in","r",stdin);
	freopen("wander.out","w",stdout);
	read(n),read(m);
	for(int i=1;i<=m;i++){
		read(u[i]),read(v[i]);
		d[u[i]]++,d[v[i]]++,mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	}
	for(int i=1;i<n;i++){
		for(int j=1;j<n;j++){
			if(j==i)a[i][j]=1;
			else if(mp[i][j])a[i][j]=-1.0/d[j];
		}
	}
	a[1][n]=1;
//	for(int i=1;i<n;i++){
//		for(int j=1;j<=n;j++)printf("%.2lf ",a[i][j]);
//		puts("");
//	}
	for(int i=1;i<n;i++){
		for(int k=i;k<n;k++){
			if(fabs(a[k][i])>eps){swap(a[k],a[i]);break;}
		}
		for(int k=1;k<n;k++){
			if(k==i)continue;
			double t=a[k][i]/a[i][i];
			for(int j=i+1;j<=n;j++){
				a[k][j]-=t*a[i][j];
			}
		}
	}
	for(int i=1;i<n;i++)a[i][n]/=a[i][i];
	for(int i=1;i<=m;i++){
		c[i]=(a[u[i]][n]/d[u[i]]+a[v[i]][n]/d[v[i]]);
	}
	sort(c+1,c+1+m);
	for(int i=1;i<=m;i++){
		ans+=c[i]*(m-i+1);
	}
	printf("%.3lf",ans);
	return 0;
}

