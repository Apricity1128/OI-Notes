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
	freopen("literary.in","r",stdin);
	freopen("literary.out","w",stdout);
}
signed main(){
	int l=read(),r=read(); 
	if(l==r){
		if(l==1) puts("0");
		else if(l==2) puts("1");
		else puts("2");
		return 0;
	}
	if(r-l==1)
	{
		if(l==1) puts("1");
		else puts("2");
		return 0;
	}
	long long ans=(r-1-((l+1)/2*2+1))/2+2;
	cout<<ans;
	return 0;
}

