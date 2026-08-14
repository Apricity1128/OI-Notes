#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<queue>
using namespace std;
const int N=2e6+10;
long long n,a[N],b[N];
long long ans,maxx,minn=0x3f3f3f3f3f3f3f3f,maxap,minap,maxbp,minbp;
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		b[n-i+1]=a[i];
		maxx=max(maxx,a[i]);
		minn=min(minn,a[i]);
	}
	for(int i=n;i>=1;i--){
		if(a[i]==minn){
			minap=i;
		}
	}
	for(int i=1;i<=n;i++){
		if(a[i]==maxx){
			maxap=i;
		}
	}
	for(int i=n;i>=1;i--){
		if(b[i]==minn){
			minbp=i;
		}
	}
	for(int i=1;i<=n;i++){
		if(b[i]==maxx){
			maxbp=i;
		}
	}
	if(maxap-minap+1>0){
		ans=max(ans,maxx-minn-maxap+minap-1);
	}
	if(maxbp-minbp+1>0){
		ans=max(ans,maxx-minn-maxbp+minbp-1);
	}
	long long smaxx,sminn,smaxp,sminp;
	for(int i=minap;i<=maxap;i++){
		if(maxx-a[i]-(maxap-i+1)>ans){
			ans=maxx-a[i]-(maxap-i+1);
			sminp=i;
			sminn=a[i];
		}
	}
	minap=sminp;
	for(int i=maxap;i>=minap;i--){
		if(a[i]-sminn-(i-minap+1)>ans){
			ans=a[i]-sminn-(i-minap+1);
		}
	}
	for(int i=minbp;i<=maxbp;i++){
		if(maxx-b[i]-(maxbp-i+1)>ans){
			ans=maxx-b[i]-(maxbp-i+1);
			sminp=i;
			sminn=b[i];
		}
	}
	minbp=sminp;
	for(int i=maxbp;i>=minbp;i--){
		if(b[i]-sminn-(i-minbp+1)>ans){
			ans=b[i]-sminn-(i-minbp+1);
		}
	}
	cout<<ans;
	fclose(stdin);
	fclose(stdout);
	return 0;
}
