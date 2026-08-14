#include <bits/stdc++.h>
#define ll long long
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
const int N=4e7+500,M=1e5+5,mod=(1<<30);
ll s[N],n;
int g[N];
__int128 pow(__int128 x) {
	return x*x;
}
int b[N];
ll p[M],l[M],r[M];
void xorshift() {
	int x=read(),y=read(),z=read();
	b[1]=read(),b[2]=read();
	int m=read();
	for(int i=1;i<=m;i++) p[i]=read(),l[i]=read(),r[i]=read();
	for(int i=3;i<=n;i++) b[i]=(1ll*x*b[i-1]+1ll*y*b[i-2]+z)%mod;
	for(int j=1;j<=m;j++) {
		for(int i=p[j-1]+1;i<=p[j];i++) {
			s[i]=(b[i]%(r[j]-l[j]+1))+l[j];
			s[i]=s[i-1]+s[i];
		}
	}
}
namespace sub1{
	
}
__int128 calc(int x) {
	return 2*s[x]-s[g[x]];
}
int head=1,tail=0,q[N];
void print(__int128 x) {
	if(x<10) return putchar(x+'0'),void();
	print(x/10);putchar(x%10+'0');
}
signed main(){
//	fil();
	n=read();
	int typ=read();
	if(typ==1) xorshift();
	else for(int i=1;i<=n;i++) s[i]=read(),s[i]=s[i-1]+s[i];
//	q[++tail]=1;
	q[++tail]=0;
	for(int i=1;i<=n;i++) {
		while(head+1<=tail&&calc(q[head+1])<=s[i]) head++;
		if(head<=tail) g[i]=q[head];
		else g[i]=i-1;
		int tmp=g[i];
		while(head<=tail&&calc(q[tail])>calc(i)) tail--;
		q[++tail]=i;
//		cout<<i<<" "<<tmp<<" "<<g[i]<<"\n";
//		for(int j=head;j<=tail;j++) cout<<q[j]<<" ";
//		cout<<endl;
	}
	__int128 ans=0;
	for(int i=n;i>=1;i=g[i]) {
		ans+=pow(s[i]-s[g[i]]);
	}
	print(ans);
//	cout<<ans<<endl;
	return 0;
}
