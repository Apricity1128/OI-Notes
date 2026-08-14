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
	freopen("std.out","w",stdout);
}
const int N=1e5+500;
char s[N];
void work() {
	int k=read();
	scanf("%s",s+1);
	int n=strlen(s+1),sb=0,sw=0,ans=0;
	for(int i=1;i<=n;i++) {
		sb+=(s[i]=='B');
		sw+=(s[i]=='W');
	}
//	cout<<sb<<" "<<sw;
	if(abs(sb-sw)>1) return puts("-1"),void();
	queue<int>q;
	if(sb==sw+1) {
		int ans=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='B'&&(i%2==0)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
			if(s[i]=='W'&&(i%2==1)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
		}
		cout<<ans<<endl;
	}else if(sw==sb+1) {
		int ans=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='B'&&(i%2==1)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
			if(s[i]=='W'&&(i%2==0)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
		}
		cout<<ans<<endl;
	}else {
		int ans=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='B'&&(i%2==1)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
			if(s[i]=='W'&&(i%2==0)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
		}
		int res=ans;
		ans=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='B'&&(i%2==0)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
			if(s[i]=='W'&&(i%2==1)) {
				if(!q.empty()&&s[q.front()]!=s[i]) {
					ans+=(k==0?1:(abs(i-q.front())));
					q.pop();
				}else {
					q.push(i);
				}
			}
		}
		cout<<min(res,ans)<<endl;
	}
	return ;
	
	
}
int main(){
	fil();
	int T=read();
	while(T--) work(); 
	return 0;
}
