#include<cmath>
#include<cstdio>
#include<iostream>
using namespace std;
const int N=2e6+100;
int n,a[N],flag=0;
int maxx=0,minx=0x3f3f3f3f;
int pmax[N],pmin[N],cnt1,cnt2;
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		maxx=max(maxx,a[i]);
		minx=min(minx,a[i]);
		if(a[i]<a[i-1]) flag=1;
	}
	if(!flag){
		if(a[1]==a[n]){
			printf("-1\n");
			return 0;
		}
		int l=0,r=0;
		for(int i=1;i<=n;i++){
			if(a[i]!=a[i+1]){
				l=i;
				break;
			}
		}
		for(int i=n;i>=1;i--){
			if(a[i]!=a[i-1]){
				r=i;
				break;
			}
		}
		printf("%d\n",a[r]-a[l]-r+l-1);
		return 0;
	}
	if(n<=5000){
		int ans=0;
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				ans=max(ans,abs(a[i]-a[j])-j+i-1);
			}
		}
		printf("%d\n",ans);
		return 0;
	}
	int ans=0;
	for(int i=1;i<n;i++){
		ans=max(ans,abs(a[i+1]-a[i])-2);
	}
	printf("%d\n",max(ans,-1));
	return 0;
}
