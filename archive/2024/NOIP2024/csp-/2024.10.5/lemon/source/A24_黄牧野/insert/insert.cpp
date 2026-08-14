#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
const int N=5e6+10;
long long n,m,k,a[N],fa[N][26],segmax[N],segmbx[N],pre1[N],pre2[N],ans;
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%lld%lld%lld",&n,&m,&k);
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
		fa[i][0]=a[i];
	}
	int H=log2(n)+1;
	for(int h=1;h<=H;h++){
		for(int j=0;j+(1<<(h-1))<=n+1;j++){
			fa[j][h]=max(fa[j][h-1],fa[j+(1<<(h-1))][h-1]);
		}
	}
	for(int i=1;i<=n-m+1;i++){
		int subh=log2(m);
		segmax[i]=max(fa[i][subh],fa[i+m-(1<<subh)][subh]);
		pre1[i]=pre1[i-1]+segmax[i];
	}
	for(int i=0;i<=n-m+2;i++){
		int subh=log2(m);
		segmbx[i]=max(fa[i][subh],fa[i+m-(1<<subh)][subh]);
		segmbx[i]=max(segmbx[i],k);
		pre2[i]=pre2[max(0,i-1)]+segmbx[i];
		ans=max(ans,pre2[i]-pre2[max((long long)0,i-m+1)]-pre1[i]+pre1[max((long long)0,i-m+1)]);
	}
	printf("%lld",ans);
	fclose(stdin);
	fclose(stdout);
	return 0;
}
