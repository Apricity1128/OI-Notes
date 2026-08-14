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
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
}
const int N=2e6+500;
char s[N];
int a[N],b[N],sum;
signed main(){
	fil();
	int n=read(),k=read();
	scanf("%s",s+1);
	for(int i=1;i<=n;i++) if(s[i]=='(' ) a[i]=1;else a[i]=-1;
	for(int i=1;i<=n;i++) sum+=a[i];
	//2x-2(k-x)=-sum
	// 2x-k=-sum,x=(k-sum)/2
	if(abs(k-sum/2)%2!=0) {
		puts("-1");return 0;
	}
	int x=(k-sum/2)/2;
	int y=k-x;
	int cnt1=0,cnt2=0;
	for(int i=1;i<=n;i++) {
		if(a[i]==-1&&cnt2<x) b[i]=1,cnt2++;
	}
	for(int i=n;i>=1;i--) {
		if(a[i]==1&&cnt1<y) {
			b[i]=-1;cnt1++;
		}
	}
	if(cnt1!=y||cnt2!=x) {
		puts("-1");return 0;
	}
	for(int i=1;i<=n;i++) {
		if(!b[i]) b[i]=a[i];		
	}
	sum=0;
	for(int i=1;i<=n;i++) {
		sum+=b[i];if(sum<0) {
			puts("-1");return 0;
		}
	}
	if(sum!=0) {
		puts("-1");return 0;
	}
	for(int i=1;i<=n;i++) {
		if(b[i]==1) putchar('(');
		else putchar(')');
	}
	return 0;
}