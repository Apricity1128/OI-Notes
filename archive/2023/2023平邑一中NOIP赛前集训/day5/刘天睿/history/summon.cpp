#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("function-sample1.in","r",stdin);
	freopen("a.in","w",stdout);
}

const int N=5500; 
int a[N],sum[N],f[N][N],ans[N][N];
int n,m;
int main(){
	fil();
	srand(time(0));
	int n=1000,m=1000,t=5;
	cout<<n<<" "<<m<<" "<<t<<endl;
	for(int i=2;i<=n;i++) {
		int fa=rand()*rand()%n;
		printf("%d %d\n",i,1);
	}
	for(int i=1;i<=m;i++) {
		int u=rand()*rand()%n+1;
		int val=rand()%100+100;
		printf("%d %d\n",u,val);
	}
	return 0;
}

