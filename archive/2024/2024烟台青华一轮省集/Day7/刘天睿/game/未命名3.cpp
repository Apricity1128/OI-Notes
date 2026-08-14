#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
void work() {
	n=read(),x=read(),y=read(),s=read();
	int sum=x;	
	for(int i=1;i<=n;i++) {
		if(s-sum>=0) {
			s-=sum;	
			sum+=y;
		} else{
			for(int j=i;j<=n;j++) {
				
			}
		}
		
			
	}
}
signed main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

