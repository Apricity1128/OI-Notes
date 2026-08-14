#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("intelligence.in","r",stdin);
	freopen("intelligence.out","w",stdout);
}
const int N=1e6+100;
int h[N],sum[N];
int gcd(int x,int y){
	if(x<y) swap(x,y);
	if(x==0||y==0) return x+y;
	return gcd(y,x%y);
}
struct node{
	int val,pos;
};
vector<node>v,vp;
int n,k;
int ans=0;
signed main(){
//	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		h[i]=read(),sum[i]=sum[i-1]+h[i];
	}
	int l=1,r=1;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<v.size();j++) {
			v[j].val=gcd(v[j].val,h[i]);  
		}
		int las=0;
		for(int j=0;j<v.size();j++) {
			if(v[j].val!=las) {
				vp.push_back(v[j]);
				las=v[j].val;
			}
		}
		v=vp;
		if(!v.empty()){
			if(v.back().val!=h[i]) v.push_back(node{h[i],i});
		} else{
			v.push_back(node{h[i],i});
		}
		vp.clear();
		for(int j=0;j<v.size();j++) {
//			cout<<v[j].val<<" ";
			if(i-v[j].pos+1>=k) {
				ans=max(ans,(sum[i]-sum[v[j].pos-1])*v[j].val);
			}
		}
//		cout<<endl;
	}
	cout<<ans<<endl;
	
	return 0;
}

