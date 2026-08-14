#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("guang.in","r",stdin);
	freopen("guang.out","w",stdout);
}
const int N=40,mod=998244353;
int s1[N],s2[N];
signed main(){
	fil();
	int n=read(),k=read();
	for(int i=1;i<=n;i++) s1[i]=read();
	for(int i=1;i<=n;i++) s2[i]=read();
	int ans=0;
	while(1){
		int cnt=0;
		for(int i=1;i<=n;i++) {
			int tag=1;
			for(int j=1;j<i;j++) {
				if(s1[j]>s1[i]) {
					tag=0;
					break;
				}
			}
			if(tag==1) cnt++;
		}
		if(cnt==k) ans++;
		ans=ans%mod;
		for(int i=1;i<=n;i++) {
			if(s1[i]!=s2[i]) break;
			cout<<ans<<endl;
			return 0;
		}
		next_permutation(s1+1,s1+n+1);
	}
	
	return 0;
}

