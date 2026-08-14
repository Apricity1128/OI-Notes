#include<iostream>
#include<iomanip>
#include<algorithm>
using namespace std;
const int N=5e2+5;
const double eps=1e-9;
int n,m,u,v,d[N],l[N][N],cnt;
double a[N][N],vi[N*N],ans;
double Abs(double x){
	if(x>0) return x;
	return -x;
}
void solve(){
	for(int i=1;i<=n;i++){
		int id=0;
		for(int j=i;j<=n;j++){
			if(Abs(a[j][i])>Abs(a[id][i])) id=j;
		}
		if(!id) break;
		for(int j=1;j<=n+1;j++) swap(a[i][j],a[id][j]);
		for(int j=1;j<=n+1;j++){
			if(i==j) continue;
			a[i][j]/=a[i][i]; 
		}
		a[i][i]=1;
		for(int j=i+1;j<=n;j++){
			for(int k=1;k<=n+1;k++){
				if(k==i) continue;
				a[j][k]-=a[j][i]*a[i][k];
			}
			a[j][i]=0;
		}
	}
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n+1;j++){
//			cout<<a[i][j]<<" ";
//		}
//		cout<<"\n";
//	}
	for(int i=n;i;i--){
		for(int j=i+1;j<=n;j++){
			a[i][n+1]-=a[i][j]*a[j][n+1];
		}
	}
}
int main(){
	freopen("wander.in","r",stdin);
	freopen("wander.out","w",stdout);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>u>>v;
		d[u]++,d[v]++;
		l[u][v]=l[v][u]=1;
	}
	a[1][n+1]=a[n][n]=1;
	for(int i=1;i<n;i++){
		a[i][i]=1;
		for(int j=1;j<=n;j++){
			if(l[i][j]){
				a[j][i]=-1.0/d[i];
			}
		}
	}
	solve();
//	for(int i=1;i<=n;i++) cout<<a[i][n+1]<<" ";
//	cout<<"\n";
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n+1;j++){
//			cout<<a[i][j]<<" ";
//		}
//		cout<<"\n";
//	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(l[i][j]){
				vi[++cnt]=1.0*a[i][n+1]/d[i];
				if(j<n) vi[cnt]+=1.0*a[j][n+1]/d[j];
			}
		}
	}
	sort(vi+1,vi+m+1);
	for(int i=1;i<=m;i++){
		ans+=1.0*(m-i+1)*vi[i];
//		cout<<vi[i]<<"\n";
	}
	cout<<fixed<<setprecision(3)<<ans<<"\n";
	return 0;
}
