#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
}
const int N=5e5+5;
char s[N];
int cnt[100];
signed main(){
//	fil();
//	int n=read();
	scanf("%s",s+1);
	int n=strlen(s+1);
	for(int i=1;i<=n;i++) cnt[s[i]-'a'+1]++;
	int ans=n+n*(n-1)/2;
	for(int i=1;i<=26;i++) {
		ans-=(cnt[i]*(cnt[i]-1))/2;
	}
	cout<<ans<<endl;
	return 0;
}
