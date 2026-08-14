#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5e5+100;
int dp[N],a[N],sum1[N],sum2[N],fa[N];
vector<int>s[N];
stack<int>q;
int ans;
void dfs(int x,int sum){
//	cout<<x<<" "<<sum<<endl;
	q.push(x);
	sum1[x]=sum1[fa[x]]+a[x];
	if(sum1[x]<0) {	
		sum1[x]=0;
		while(!q.empty()) {
			sum2[sum1[q.top()]]=0;
			q.pop();
		}
	}else{
		if(a[x]==-1) {
			if(sum2[sum1[x]+1]>0) cout<<x<<endl;
			sum+=sum2[sum1[x]+1];
			sum2[sum1[x]+1]=0;
		}
	}
	if(a[x]==1) sum2[sum1[x]]++;
	ans^=(sum*x);
	for(int i=0;i<s[x].size();i++) {
		dfs(s[x][i],sum);
	}
//	if(a[x]==1) sum2[sum1[x]]--;
//	if(!q.empty()) if(q.top()==x) q.pop();
}
int main(){
	int n;
	cin>>n;
	for(int i=1;i<=n;i++) {
		char x;
		cin>>x;
		if(x=='(') a[i]=1;
		else a[i]=-1;
	}
	for(int i=1;i<n;i++){
		int x;
		scanf("%d",&x);
		s[x].push_back(i+1);
		fa[i+1]=x;
	}
	dfs(1,0);
	cout<<ans<<endl;
	return 0;
}
