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
mt19937 mt(time(0));
map<int,unsigned int>mp;
set<int>s,s1,s2;
const int N=2e5+500;
int a[N],b[N],h1[N],h2[N];
int main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read(),s.insert(a[i]);
	for(int i=1;i<=n;i++) b[i]=read(),s.insert(b[i]);
	for(int x:s) {
		int t=mt()%(int(1e9));
		mp[x]=t;
	}
	for(int i=1;i<=n;i++) a[i]=mp[a[i]],b[i]=mp[b[i]];
	for(int i=1;i<=n;i++) {
		h1[i]=h1[i-1],h2[i]=h2[i-1];
		if(s1.find(a[i])==s1.end()) h1[i]=h1[i]^a[i];
		s1.insert(a[i]);
		if(s2.find(b[i])==s2.end()) h2[i]=h2[i]^b[i];
		s2.insert(b[i]);
	}
	int Q=read();
	for(int i=1;i<=Q;i++) {
		int l=read(),r=read();
		if(h1[l]==h2[r]) {
			puts("Yes");
		}else{
			puts("No");
		}
	}
	return 0;
}

