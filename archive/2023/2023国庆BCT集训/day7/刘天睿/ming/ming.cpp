#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("ming.in","r",stdin);
	freopen("ming.out","w",stdout);
}
const int N=3e5+500;
int n;
int a[N];
struct node{
	int id,val;
};
stack<node>st,st2;
int pos[N],qz[N],pos2[N],ans;
signed main(){
	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),qz[i]=qz[i-1]+a[i];
	for(int i=1;i<=n;i++) {
		while(!st.empty()&&st.top().val>=a[i] ) {
			st.pop();
		}
		if(!st.empty()) pos[i]=st.top().id;else pos[i]=0;
		st.push(node{i,a[i]});
	}
	for(int i=n;i>=1;i--) {
		while(!st2.empty()&&st2.top().val>=a[i] ) {
			st2.pop();
		}
		if(!st2.empty()) pos2[i]=st2.top().id;else pos2[i]=n+1;
		st2.push(node{i,a[i]});		
	}
	for(int i=1;i<=n;i++) {
		ans=max(ans,a[i]*(qz[pos2[i]-1]-qz[pos[i]]));
	}
	cout<<ans<<endl;
	return 0;
}
