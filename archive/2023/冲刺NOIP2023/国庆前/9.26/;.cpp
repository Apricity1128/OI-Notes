#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e7+100; 
int tag[N];
int qsm(int x,int k){
	if(k==0) return 1;
	if(k==1) return x;
	int s=qsm(x,k/2);
	s=s*s;
	if(k%2==1) s=s*x;
	return s;
}
priority_queue<int>q;
vector<int>s;
signed main(){
	int T=1;
	for(int i=0;i<=28;i++) {
		for(int j=0;j<=12;j++){
			int t=qsm(2,i)*qsm(5,j);
			if(t>=N-100) continue;
			tag[t]=1;
			q.push(-t);
		}
	}
	while(!q.empty()) {
		s.push_back(-q.top());q.pop(); 
	}
while(T--){
	int n=read();
int ans=0;
	for(int i=0;i<s.size();i++) {
		int x=s[i];
		if(x>n) continue;
		for(int j=1;j<=n/x;j++) {
			if(j%2==0||j%5==0) continue;
			ans+=(n/j);
		}
	}
	cout<<ans<<endl;
}
	return 0;
}

