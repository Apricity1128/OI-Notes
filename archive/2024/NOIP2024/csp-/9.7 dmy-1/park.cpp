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
const int N=2e5+5;
int a[N],l[N];
map<int,int>mp;
int typ[N],b[N]; 
int zuijin(int x) {
	
	if(st.lower_bound(x)==) {
		
	} else{
		
	}
}
int main(){
//	fil();
	int n=read(),m=read(),k=read();
	a[1]=0;
	set<int>st;
	for(int i=2;i<=m;i++) {
		a[i]=read();
		st.insert(a[i]);
	}
	for(int i=1;i<=m;i++) {
		l[i]=read(); 
		mp[a[i]]=l[i];
	}
	set<int>st1,st2;
	for(int i=1;i<=n;i++) {
		typ[i]=read(),b[i]=read();
		if(typ[i]==0) st1.insert(b[i]);
		else st2.insert(b[i]);
	}
	int x=0;
	while(1) {
		int nxt=*lower_bound(st.begin(),st.end(),x);
		int pre=*(--lower_bound(st.begin(),st.end(),x));
		if(abs(pre-x)<abs(las-x)) {
			if(zuijin(pre)==x) {
				
			}
		}else {
			if() {
				
			}
		}
	}
	for(int i=1;i<=n;i++) {
		if(ty)
	}
	return 0;
}

