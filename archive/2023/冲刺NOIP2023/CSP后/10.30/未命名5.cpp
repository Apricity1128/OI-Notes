#include <bits/stdc++.h>
#define int long long
#define db if(0)
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("fishing.in","r",stdin);
	freopen("fishing.out","w",stdout);
}
const int N=110;
deque<int>q; 
queue<int>a[N];
unordered_map<int,int>vis;
int rc[N];
signed main(){
	fil();
	while(1) {
		int n=read(),m=read(),l=read(),s=read(),T=read();
		if(n==-1) break;
		while(!q.empty()) q.pop_back();
		for(int i=1;i<=n;i++) while(!a[i].empty()) a[i].pop();
		for(int i=1;i<=n;i++) rc[i]=0;
		vis.clear();
		for(int i=1;i<=n;i++) 
		for(int j=1;j<=l;j++) {
			a[i].push(read());//=read();
		}
		int nn=n;
		for(int i=1;i<=T;i++) {
			if(nn==1) break;
			for(int j=1;j<=n;j++) {
				if(rc[j]) continue;
				db cout<<q.size()<<endl;
				int x=a[j].front();a[j].pop();
				if(x==s) {
					db cout<<"!\n";
					if(q.empty()) {
					db	cout<<"*";
						vis[x]=1;
						q.push_back(x);
					}
					else{
						q.push_back(x); 
						while(!q.empty()) {						
							vis[q.front()]=0;
							a[j].push(q.front());q.pop_front();
						}
					} 
				}else{
					if(vis[x]!=0) {
					db	cout<<"?\n";
						stack<int>st;
						while(!q.empty()) {
							int t=q.back();q.pop_back();
							vis[t]=0;
					db		cout<<t<<endl;
							st.push(t);
							if(t==x) {
								while(!st.empty()) {
									int y=st.top();st.pop();
									a[j].push(y);
								}
								break;
							}
						}
						a[j].push(x);
 						vis[j]=0;
					}else{
						q.push_back(x);
						vis[x]=1;
					}
				}
				if(a[j].empty()) {
					nn--;
					rc[j]=i;
					continue;
				}
				if(nn==1) {
					break;
				}
				db cout<<i<<" "<<j<<" "<<a[j].size()<<endl;;
			}
		}
		for(int i=1;i<=n;i++) {
			int x=a[i].size();
			if(rc[i]) printf("-%lld ",rc[i]);
			else printf("%lld ",x);
		}
		printf("\n");
		for(int i=1;i<=n;i++) {
			if(rc[i]) printf("\n");
			else {
				while(!a[i].empty()) {
					printf("%lld ",a[i].front());
					a[i].pop();
				}
				printf("\n");
			}
		}
	}
	return 0;
} 	
