#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,flag=1;
int a[2000005],ans=-1;
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
	}
	for(int i=1;i<=n;i++){
		int maxx=a[i],minn=a[i];
		for(int j=i+1;j<=n;j++){
			maxx=max(maxx,a[j]);
			minn=min(minn,a[j]);
			ans=max(ans,maxx-minn-j+i-1); 
		}
	}
	printf("%d",ans);
	fclose(stdin);
	fclose(stdout);
	return 0;
}
