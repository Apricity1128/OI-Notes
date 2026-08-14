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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e6+500;
char s[N],t[N];
int R[N];
signed main(){
//	fil();
	int n=read();
	scanf("%s",t+1);
	int m=0;
	s[0]='!';
	s[m=1]='#';
	for(int i=1;i<=n;i++) {
		s[++m]=t[i],s[++m]='#';
	}
	s[m+1]='?';
	int c=0,r=0,ans=0;
	for(int i=1;i<=m;i+=2) {
		R[i]=(r<i?1:min(r-i+1,R[2*c-i]));
		while(s[i+R[i]]+s[i-R[i]]=='1'+'0'||s[i+R[i]]+s[i-R[i]]=='#'*2) R[i]++;
		if(s[i]=='#') {
//			cout<<i<<" "<<R[i]<<endl;
			ans+=(R[i]/2);
		}
		if(i+R[i]-1>r) r=i+R[i]-1,c=i;
	}
	cout<<ans;
	return 0;
}

