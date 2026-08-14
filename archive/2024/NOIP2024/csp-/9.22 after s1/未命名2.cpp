#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("wander.in","r",stdin);
//	freopen("a.out","w",stdout);
}
#define db double
const db eps=1e-8;
const int N=505;
db a[N][N];
db f[N];
db du[N];
struct node{
	int u,v;
	db val;
};
node bian[N*N];
bool cmp(node a,node b){
	return a.val>b.val;
}
vector<int>s[N]; 
int main() {
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		bian[i]=node{u,v};
		s[u].push_back(v);
		s[v].push_back(u);
		du[u]++,du[v]++;
	}
	a[1][n]=1;
	for(int i=1;i<n;i++) {
		a[i][i]=1;
		for(int j=0;j<s[i].size();j++) {
			int y=s[i][j];
			if(y!=n)
				a[i][y]=-(1.000/(1.00*du[y]));
		}
	}
//	for(int i=1;i<n;i++) {
//		for(int j=1;j<n+1;j++) {
//			cout<<a[i][j]<<" ";
//		}
//		cout<<endl; 
//	}
	for(int j=1;j<n;j++) {
		int maxi=j;
		for(int i=j+1;i<n;i++) {
			if(fabs(a[i][j])>fabs(a[maxi][j])) maxi=i;
		}
		for(int i=1;i<n+1;i++) {
			swap(a[j][i],a[maxi][i]);
		}
		for(int i=1;i<n;i++) {
			if(i==j) continue;
			db tmp=a[i][j]/a[j][j];
			for(int k=j+1;k<n+1;k++) {
				a[i][k]-=tmp*a[j][k];
			}
		}
		
	}
	for(int i=1;i<n;i++) {
		f[i]=a[i][n]/a[i][i];
	}
	for(int i=1;i<=m;i++) {
		int u=bian[i].u,v=bian[i].v;
		bian[i].val=f[u]/du[u]+f[v]/du[v];
	}
	sort(bian+1,bian+1+m,cmp);
	db ans=0;
	for(int i=1;i<=m;i++) {
		cout<<bian[i].val<<endl;
		ans+=(i*1.00)*(bian[i].val);
	}
	printf("%.3lf",ans);
	return 0;
}
