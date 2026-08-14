#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_sample.in","r",stdin);
	freopen("sample.out","w",stdout);
}
const int N=1e6+5;
int t[N];
struct node{
	int a,b;
}s[N];
bool cmp(node a,node b){
	return a.b<b.b;
}
int die[N];
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
//		a[i]=read();
		s[i].a=read();
//		int x=a[i],cnt=0;
//		while(x) {
//			if(x&1) t[cnt]++;
//			x=x/2;
//			cnt++; 
//		}
	} int ans=0;
	for(int i=1;i<=n;i++) {
//		b[i]=read();
		s[i].b=read();
//		int x=a[i],tag=1,cnt=0;
//		while(x) {
//			if(x&1) if(t[cnt]==1) tag=0;
//			x=x/2;
//			cnt++;
//		}
//		//if(tag) 
//		ans+=b[i];
	}
	sort(s+1,s+1+n,cmp);
	for(int i=1;i<=n;i++) {
		int tag=0;
		for(int j=1;j<=n;j++) {
			if(die[j]) continue;
			if((s[i].a|s[j].a)!=0) {
				tag++;
			}
		} 
		if(tag==n-i) {
			die[i]=1;
		}
		else ans+=s[i].b;
	}
	for(int i=0;i<=m;i++) cout<<t[i]<<endl;
	cout<<ans;
	return 0;
}
