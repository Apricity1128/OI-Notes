#include<iostream>
#include<cstdio>
using namespace std;
int a[1000010];
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	int n;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	int ans=0;
	for(int i=1;i<=n;i++){
		int maxx=0,minn=0x3f3f3f3f;
		for(int j=i;j<=n;j++){
			maxx=max(maxx,a[j]);
			minn=min(minn,a[j]);
			ans=max(ans,maxx-minn-j+i-1);
		}
	}
	cout<<ans;
	return 0;
}
