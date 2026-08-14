#include <bits/stdc++.h>
using namespace std;
int n,num=0;
long long a[2000006],ans=0;
long long p[2000006],q[2000006];
struct node{
	long long topp,ida,idk;
}st[2000006];
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
		p[i]=a[i]-i;
		q[i]=a[i]+i;
	}
	st[0].idk=1e10;
	st[0].ida=-1e10;
	for(int i=n;i>=1;i--){
		while(num>0&&st[num].topp<a[i])num--;
		st[++num].topp=a[i];
		ans=max(ans,st[num-1].ida-p[i]-1);
		st[num].ida=max(p[i],st[num-1].ida);
	}
	num=0;
	for(int i=1;i<=n;i++){
		while(num>0&&st[num].topp<a[i])num--;
		st[++num].topp=a[i];
		ans=max(ans,st[num-1].ida-q[i]-1);
		st[num].ida=max(q[i],st[num-1].ida);
	}
	cout<<ans<<endl;
	return 0;
}
