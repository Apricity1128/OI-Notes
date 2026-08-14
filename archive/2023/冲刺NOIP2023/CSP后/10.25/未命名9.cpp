#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define double long double
const int N=500010;
int n;
int fa[N];
vector<int> nei[N];
double p[N];int a[N];
double dp[N];
void dfs(int x=1){
	dp[x]=p[x];
	for(int i=0;i<nei[x].size();i++){
		int y=nei[x][i];
		dfs(y);
		dp[x]*=1-dp[y];
	}
}
struct matrix{
	double b[3][3];
	matrix(double x=1){
		memset(b,0,sizeof(b));
		for(int i=0;i<3;i++)b[i][i]=x;
	}
	double *operator[](int x){return b[x];}
	friend matrix operator*(matrix x,matrix y){
		matrix z(0);
		for(int k=0;k<3;k++)for(int i=0;i<3;i++)for(int j=0;j<3;j++)z[i][j]+=x[i][k]*y[k][j];
		return z;
	}
	friend vector<double> operator*(matrix x,vector<double> y){
		vector<double> z(3,0);
		for(int k=0;k<3;k++)for(int i=0;i<3;i++)z[i]+=x[i][k]*y[k];
		return z;
	}
	void prt(){
		for(int i=0;i<3;i++)for(int j=0;j<3;j++)cout<<b[i][j]<<" \n"[j==2];
		puts("-------------------");
	}
}Mat[N];
void dfs0(int x=1){
	cout<<x<<endl;
	Mat[x].prt();
	for(int i=0;i<nei[x].size();i++){
		int y=nei[x][i];
		matrix &m=Mat[y];
		double v=dp[x]/(1-dp[y]);
		cout<<v<<endl;
		m[0][0]=-v,m[0][1]=v,m[0][2]=0;
		m[1][0]=0,m[1][1]=1,m[1][2]=0;
		m[2][0]=a[x]*(-v),m[2][1]=a[x]*v,m[2][2]=1;
		m=Mat[x]*m;
		dfs0(y);
	}
}
int main(){
//	freopen("salary.in","r",stdin);freopen("salary.out","w",stdout);
	cin>>n;
	for(int i=2;i<=n;i++){
		int x;
		scanf("%d",&x);
		fa[i]=x;
		nei[x].pb(i);
	}
	for(int i=1;i<=n;i++)scanf("%Lf",p+i);
	for(int i=1;i<=n;i++)scanf("%d",a+i);
	dfs();
	dfs0();
	double ans=0;
	for(int i=1;i<=n;i++){
		vector<double> v=Mat[i]*vector<double>({1,1,0});
		double sum=v[2];
		sum*=dp[i];
		if(sum>0)ans+=sum;
	}
	printf("%.6Lf\n",ans);
	return 0;
}
