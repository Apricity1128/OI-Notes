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
	freopen("subset.in","r",stdin);
	freopen("subset.out","w",stdout);
}
struct vec{
	int x,y;
		vec operator - (vec b) {
		return vec{b.x-x,b.y-y};
	}
	int operator * (vec b) {
		return x*b.y-y*b.x;
	}
};
void checkmin(vec &a,vec b) {
	if(a.x*a.y>b.x*b.y) {
		a=b;
	}
	else if((a.x*a.y==b.x*b.y)&&a.x>b.x) {
		a=b;
	}
	return ;
}
const int M=1e4+55;
struct node{
	int a,b,c,w;
	bool operator < (node b) const{
		return w<b.w;
	}
}e[M];
const int N=1100;
int n;
vec ans;
int p[N],cnt;
bool insert(int x) {
	for(int i=25;i>=0;i--) {
		if(x&(1<<i)) {
			if(p[i]) x^=p[i];
			else {
				p[i]=x,cnt++;return 1;
			}
		} 
	}
	return 0;
} 
vec kru() {
	vec res={0,0};
	sort(e+1,e+1+n);
	memset(p,0,sizeof p);
	for(int i=1;i<=n;i++) {
		if(insert(e[i].a)) {
			res.x+=e[i].b,res.y+=e[i].c;
		} 
	}
	checkmin(ans,res);
	return res;
}
void solve(vec v1,vec v2) {
	for(int i=1;i<=n;i++) {
		e[i].w=(v1.y-v2.y)*e[i].b-(v1.x-v2.x)*e[i].c;
	}
	vec v3=kru();
	checkmin(ans,v3);
	if((v2-v1)*(v3-v1)>=0) return ;
	solve(v1,v3);solve(v3,v2); 
}
void work() {
	ans={1000000000,1000000000};
	n=read();
	for(int i=1;i<=n;i++) {
		int a=read(),b=read(),c=read();
		e[i]=node{a,b,c,0}; 
	}
	for(int i=1;i<=n;i++) e[i].w=e[i].b;
	vec v1=kru();
	checkmin(ans,v1);

	for(int i=1;i<=n;i++) e[i].w=e[i].c;
	vec v2=kru();
	checkmin(ans,v2);
	solve(v1,v2);
	cout<<ans.x*ans.y<<endl;
} 
signed main(){
	fil();
	int T=read();
	while(T--) {
		work();
	}
	return 0;
}

