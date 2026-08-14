#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define mkp make_pair
#define fi first
#define se second
using namespace std;
int n;
int a[2000005];
int mx=-0x3f3f3f3f;
int jp=-0x3f3f3f3f,jq=0x3f3f3f3f;
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d",a+i);
	}
	for(int i=1;i<=n;i++){
		jq=min(jq,a[i]-i);
		jp=max(jp,a[i]+i);
		mx=max(mx,a[i]-i-1-jq);
		mx=max(mx,jp-a[i]-i-1);
	}
	cout<<mx<<"\n";
	return 0;
}
