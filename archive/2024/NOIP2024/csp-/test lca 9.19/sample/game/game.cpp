#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("game3.in","r",stdin);
	freopen("game.out","w",stdout);
}
const int N=1e6+6;
pii a[N];
signed main(){
	fil();	
	int n=read(),ans=1e17;
	for(int i=1;i<=n;i++) a[i]=pii(read(),-1);
	for(int i=n+1;i<=n*2;i++) a[i]=pii(read(),1);
	n=n*2;
	sort(a+1,a+1+n);
	int tot=0,sum=0;
	for(int i=1;i<=n;i++) {
		if(sum>=0) tot+=a[i].fi-a[i-1].fi;
		else tot+=(a[i].fi-a[i-1].fi)*3;
		sum+=a[i].se;
		ans=min(ans,(a[n].fi-a[i].fi)*2+tot);
	}
	cout<<ans<<endl;
	return 0;
}

