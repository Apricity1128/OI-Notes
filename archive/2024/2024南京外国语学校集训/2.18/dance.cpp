#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("dance.in","r",stdin);
	freopen("dance.out","w",stdout);
}
int mod,n;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
const int N=1e6+500;
set<int>a,b;
int c[N];
signed main(){
	fil();
	mod=read(),n=read();
	int cnt=0;
	for(int i=1;i<=n;i++) {
		int op=read(),x=read();
		if(op==0){
			if(a.find(x)==a.end()) a.insert(x);
		} 
		else c[++cnt]=x;
	}
	random_shuffle(c+1,c+1+cnt); 
	a.insert(1);
	for(int i=0;i<mod;i++) if(a.find(i)==a.end()) b.insert(i);
	int B=min(cnt/10,1000ll);
	for(int i=1;i<=cnt;i++) {
		if(a.size()<=(mod/2)) {
			vector<int>v;
			for(int x:a) {
				int y=x*c[i]%mod;
				if(a.find(y)==a.end()) v.push_back(y);//a.insert(y),b.erase(y);
			}
			for(int x:v) if(a.find(x)==a.end()) a.insert(x),b.erase(x);
		}else{
			vector<int>v;
			for(int x:b) {
				int y=x*ksm(c[i],mod-2)%mod;
				if(a.find(y)!=a.end()) {
					v.push_back(x);
				}
			}
			for(int y:v) {
				b.erase(y);a.insert(y);
			}
		}
	}
	cout<<a.size()<<endl;
	return 0;
}

