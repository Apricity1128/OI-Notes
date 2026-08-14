#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=1011;
char s[N];
int main(){
	//fil();
	int T=read();
while(T--) {
	int n=read(),ans=0;
	scanf("%s",s+1);
	for(int i=1;i<=n;i++) {
		int cnt=0;
		while(s[i]!='#'&&i<=n) {
			cnt++;
			i++;
		}
		if(cnt<=2) ans+=cnt;
		else {
			ans=2;
			break;
		}
	}
	cout<<ans<<endl;
}
	return 0;
}

