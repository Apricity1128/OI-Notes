#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("humility.in","r",stdin);
	freopen("humility.out","w",stdout);
}
int calc(int x){
	int res=0;
	while(x) {
		res+=x%10;
		x/=10;
	}
	return res;
}
int k;
int ans=0x3f3f3f3f,num=1111;
void dfs(int x,int len){
	if(x<ans) {
		ans=x;
		num=len;
	}	
	else if(ans==x) {
		num=min(num,len);
	}
	if(len==12) return ;
	dfs(x+k,len+1);
	dfs(calc(x),len+1);
}
signed main(){
	fil();
	int T=read();
while(T--) {
	int n=read();
	k=read();
	dfs(n,0);
	printf("%lld %lld\n",ans,num);
	ans=0x3f3f3f3f,num=10000;
}
	return 0;
}

