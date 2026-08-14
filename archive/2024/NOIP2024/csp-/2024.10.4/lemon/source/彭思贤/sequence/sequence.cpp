#include<iostream>
#include<iomanip>
#include<cmath>
#include<cstdio>
#include<algorithm>
#include<string>
#include<cstring>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#define ll long long
#define N 2000005
#define inf 0x3f3f3f3f3f3f3f3f
using namespace std;
void read(ll &x){
	char a=getchar();
	x=0;
	while(a>='0'&&a<='9'){
		x=x*10+(a-'0');
		a=getchar();
	}
	return;
}
ll n;
ll a[N];
ll max_l[N],max_r[N],min_l[N],min_r[N];
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	read(n);
	for(int i=1;i<=n;i++){
		read(a[i]);
	}
	max_r[n+1]=inf;
	min_r[n+1]=inf;
	max_l[0]=-inf;
	min_l[0]=-inf;
	for(ll i=1;i<=n;i++){
		max_l[i]=max(max_l[i-1],i+a[i]);
		min_l[i]=max(min_l[i-1],i-a[i]);	
	}
	for(ll i=n;i>=1;i--){
		max_r[i]=min(max_r[i+1],i-a[i]);
		min_r[i]=min(min_r[i+1],i+a[i]);
	}
	ll ans=-inf;
	for(int i=1;i<=n;i++){
		ans=max(ans,max(max_l[i]-min_r[i],min_l[i]-max_r[i]));	
	}
	printf("%lld",ans-1);
	putchar('\n');
	fclose(stdin);
	fclose(stdout);
	return 0;
}
