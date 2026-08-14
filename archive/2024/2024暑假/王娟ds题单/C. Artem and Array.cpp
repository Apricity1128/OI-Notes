#include <bits/stdc++.h>
#define ll long long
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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+500;
struct ha{
	int nxt,pre,val;
}a[N];
int b[N],c[N];
void insert(int u,int v,int k) {
	//insert v after u
	a[v].nxt=a[u].nxt;
	a[a[u].nxt].pre=v;
	a[u].nxt=v;
	a[v].pre=u;
	a[v].val=k;
}
void del(int u) {
	int t=a[u].pre;
	a[t].nxt=a[u].nxt;
	a[a[u].nxt].pre=t;
}
bool judge(int i) {
	if(a[a[i].pre].val>=a[i].val&&a[a[i].nxt].val>=a[i].val) return 1;
	return 0;
}
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) c[i]=read(),insert(i-1,i,c[i]);
	a[n].nxt=n+1;
	long long ans=0,cnt=0;
	for(int i=1;i<=n;i=a[i].nxt) {
//		cout<<i<<endl;
		if(judge(i)) {
//			cout<<i<<endl;
			ans+=min(a[a[i].pre].val,a[a[i].nxt].val);
			del(i);
			int t=i;
			while(judge(a[t].pre)) {
//				cout<<t<<endl;
				ans+=min(a[a[a[t].pre].pre].val,a[a[a[t].pre].nxt].val);
				del(a[t].pre);t=a[t].pre;				
			}
		}
	} 
	for(int i=1;i<=n;i=a[i].nxt) {
//		cout<<a[i].val<<" ";
		b[++cnt]=a[i].val;
	}
	sort(b+1,b+1+cnt);
	for(int i=1;i<=cnt-2;i++) {
		ans+=b[i]; 
	}
	cout<<ans<<endl;
	
	return 0;
}

