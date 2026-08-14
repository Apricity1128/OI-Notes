#include <bits/stdc++.h>
#define ll long long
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
	freopen("zero.in","r",stdin);
	freopen("zero.out","w",stdout);
}
int n;
vector<int>a;
int check_sum(int p,int len,int sum) {
	if(len==a.size()) {
		if(sum==0) return 1;
		return 0;
	}
	int tot=0;
	tot+=check_sum(p,len+1,sum+a[len]);
	tot+=check_sum(p,len+1,sum);
	return tot;
}
int vis[1024],cnt[1000],dp[1000]; 
void work(int k) {
	k--;
	int V=30,M=3;
	for(V=20;V<=100;V++) {
		for(M=2;M<=5;M++) {
			a.clear();
			a.push_back(-V); 
			memset(dp,0,sizeof dp);
			dp[0]=1;
			for(int i=1;i<=V;i++) {
				int cnt=0;
				while(cnt<=M) {
					if(dp[V]+dp[V-i]>k) break;
					cnt++;
					a.push_back(i);
					for(int j=V-i;j>=0;j--) dp[i+j]+=dp[j]; 
				}
			}
			if(a.size()>30) continue; 
			cout<<a.size()<<endl;
			for(int x:a) cout<<x<<" ";	
			cout<<endl;
			return ;
		}
	}
}
int main(){
	fil();
	int t=read();
	while(t--) work(read());
	return 0;
}
