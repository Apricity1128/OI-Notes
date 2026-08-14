#include <bits/stdc++.h>
using namespace std;
long long Q,f[2020];
long long dfs(long long x){
	if(x==1) return 0;
//	if(f[x]) return f[x];
	if(x%2==0) {
		return dfs(x/2)+1;
	}else{
		return dfs(x*3+1)+1;
	}
}
long long x;
int main(){
	freopen("guess.in","r",stdin);
	freopen("guess.out","w",stdout); 
	int Q;
	cin>>Q;
	while(Q--){
		scanf("%lld",&x);
		printf("%lld\n",dfs(x));	
	}
	
	return 0;
}
