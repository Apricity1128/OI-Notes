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
	freopen("will.in","r",stdin);
	freopen("will.out","w",stdout);
}
int k;
inline int lowbit(int x) {
	int cnt=1;
	while(x) {
		if(x%k!=0) {
			return cnt*(x%k);
		} 
		x/=k;
		cnt*=k;
	}
}
int n;
const int N=5e5+500;
int t[N],mx;
void upd(int x,int k) {
	int tot=0;
	while(x<=n) {
		tot++;
		t[x]^=k;
		x=x+lowbit(x);
	}
	mx=max(mx,tot);
}
int qry(int x) {
	int ans=0,tot=0;
	while(x) ans^=t[x],x-=lowbit(x),tot++;
	mx=max(mx,tot);
	return ans;
}
int countpopc(int x) {
	int tot=0;
	while(x<=n) {
		tot++;x+=lowbit(x);	cout<<x<<"\n";	
//		if(tot>=100) {
//			return -1;
//		}
	}
	return 1;
}
signed main(){
	fil();
	n=read();int q=read();
	k=read();
	for(int i=1;i<=q;i++) {
		int op=read();
		if(op==1) {
			int x=read(),v=read();
			upd(x,v);
		}else{
			int x=read();
			cout<<qry(x)<<"\n";
		}
	}
	return 0;
	
}