#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
const int MOD=1e9+7;
int T,n,m,t,k;
struct node{
	int x,y;
}block[20010];
long long ans;
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		scanf("%d%d%d%d",&n,&m,&k,&t);
		for(int i=1;i<=t;i++){
			scanf("%d%d",&block[i].x,&block[i].y);
		}
		if(k==3){
			break;
		}
		ans=((n*m)%MOD*(n*m)%MOD)%MOD;
		ans=(ans-3*4-4*2*(n+m-4)-5*(n-2)*(m-2)+MOD)%MOD;
		for(int i=1;i<=t;i++){
			int x=block[i].x,y=block[i].y;
			if((x==1||x==n)&&(y==1||y==m)){
				ans=(ans-(n*m-3)+MOD)%MOD;
			}
			else if(x==1||x==n||y==1||y==m){
				ans=(ans-(n*m-4)+MOD)%MOD;
			}
			else{
				ans=(ans-(n*m-5)+MOD)%MOD;
			}
		}
		printf("%lld\n",ans/2);
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
