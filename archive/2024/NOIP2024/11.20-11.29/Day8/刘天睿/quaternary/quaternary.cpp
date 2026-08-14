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
	freopen("quaternary.in","r",stdin);
	freopen("quaternary.out","w",stdout);
}
const int N=65;
int n,r;
map<int,int>inq;
int mi[N];	int base=4;
namespace sub1{
	void work() {
		int tot=0;priority_queue<int>q;
		q.push(-n);
		while(!q.empty()) {
			int x=-q.top();q.pop();
			if(tot<=r) {
				cout<<x<<"\n";
				tot++;
			}else {
				return ;
			}
			int tmp=x;
			vector<int>v(32,0);
			int cnt=0;
			while(tmp!=0) {
				int t=tmp%base;tmp/=base;
				v[cnt++]=t;
			}
			for(int i=1;i<cnt;i++) {
				if(v[i]<v[i-1]) {
					int nx=(x-v[i]*mi[i]+v[i-1]*mi[i]-v[i-1]*mi[i-1]+v[i]*mi[i-1]);
					if(!inq[nx]) {
						q.push(-nx);inq[nx]=1;
					}
				}
				if(i>1) {
					if(v[i]<v[i-2]) {
						int nx=(x-v[i]*mi[i]+v[i-2]*mi[i]-v[i-2]*mi[i-2]+v[i]*mi[i-2]);
						if(!inq[nx]) {
							q.push(-nx);inq[nx]=1;
						}
					}
				}
			}
		}
		for(int i=tot+1;i<=r;i++) puts("-1");
	}
}
signed main(){
	fil();
	n=read();
	r=read();
	mi[0]=1;
	for(int i=1;i<=30;i++) mi[i]=mi[i-1]*base;
	sub1::work();
	return 0;
}
