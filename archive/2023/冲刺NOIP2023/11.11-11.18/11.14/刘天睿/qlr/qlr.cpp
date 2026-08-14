#include <bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=(c=='-'?-1:1);
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_qlr3.in","r",stdin);
//	freopen("qlr.out","w",stdout);
}
const int N=1e5+505; 
struct node{
	int x,y;
}s[N];
bool cmp(node a,node b){
	if(a.x==b.x) return a.y<b.y;
	return a.x<b.x;
}
int t1[N],t2[N],t3[N];
signed main() {
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int x=read(),y=read();
		s[i]=node{y,x};
	}
	sort(s+1,s+1+n,cmp); //行优先 
	int res1=0,res2=0,cnt1=0,cnt2=0,ans=1e15;
	for(int i=n;i>=1;i--) {
		if(!t2[s[i].y]) {
			res2+=s[i].x*2;
			cnt2++;
		}
		t2[s[i].y]++;
	}
	int j=1,k=1;
	int B=1e5;
	for(int i=1;i<=B;i++) {
		res2-=cnt2*2;
		for(;k<=n&&s[k].x==i;k++) {
			t2[s[k].y]--;
			if(t2[s[k].y]==0) cnt2--;
		}
//		cout<<i<<" "<<res1<<" "<<res2<<endl;
		ans=min(ans,(B-1)+res1+res2);
		for(;j<=n&&s[j].x==i;j++) {
			t1[s[j].y]++;
			if(t1[s[j].y]==1) {
				cnt1++;
			}
		}
		res1+=cnt1*2;

	}
	cout<<ans;
	return 0;
}

