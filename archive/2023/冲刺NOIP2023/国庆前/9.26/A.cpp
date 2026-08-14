#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e13+100; 
int qsm(int x,int k){
	if(k==0) return 1;
	if(k==1) return x;
	int s=qsm(x,k/2);
	s=s*s;
	if(k%2==1) s=s*x;
	return s;
}
vector<int>q;
int calc(int a,int b) {
	int l=+(a-1)/2+(a-1)/5-(a-1)/10,r=-b/2-b/5+b/10;
	return l+r;
}
signed main(){
	freopen("num.in","r",stdin);
	freopen("num.out","w",stdout);
	int T=read();
	for(int i=0;i<=20;i++) {
		for(int j=0;j<=log2(N/(qsm(5,i)));j++) {
			int t=qsm(2,j)*qsm(5,i);
			
			if(t<0) continue;
			if(t>=N-100) continue;
//			cout<<t<<endl;
			q.push_back(t);
		}
	}

	sort(q.begin(),q.end());
while(T--){
int d=q.size();

	int n=read();
int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		while(d&&q[d-1]>n/l) d--;
		r=n/(n/l);
		ans+=(r-l+1+calc(l,r))*d*(n/l);
	}
	
	
	printf("%lld\n",ans);
}
	return 0;
}

