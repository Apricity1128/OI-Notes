#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("enumerate.in","r",stdin);
	freopen("enumerate.out","w",stdout);
}
struct node{
	int a,b,c;
};
vector<node>q; //priority_queue?
bool cmp(node x,node y){
	if(x.a==y.a) {
		if(x.b==y.b) return x.c<y.c;
		return x.b<y.b;
	}
	return x.a<y.a;
}
signed main(){
//	fil();
	int n=read(),n3=read(),P=read();
	ll cnt=0;
	int tag=0;
	int B=1e5;
	for(int a=1;a<=P;a++) {
		for(int c=n3+1;c<=P;c++) {
			int x=(n*n+1)%a;
			if(n3-x+c*((int)1e7)<=0) return 0;
			int ys=(n3-x+c*((int)1e7))%c;  //减成小数？ 
			if(tag==0) {
				for(int b=ys;b<=P;b+=c) {
					q.push_back(node{a,b,c}); 
				}
			}
			cnt+=(1ll*(P-ys)/(1ll*c)+1ll);
		}
		if(q.size()>=B) tag=1;
	}
	cout<<cnt<<endl;
	sort(q.begin(),q.end(),cmp);
	for(int i=0;i<min(B,(int)q.size());i++) {
		printf("%lld %lld %lld\n",q[i].a,q[i].b,q[i].c);
	}
	
	return 0;
}
