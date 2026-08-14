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
const int N=5e5+500;
int a[N],t[N],b[N];
pii c[N];
void work() {
	int n=read();
	for(int i=0;i<=n;i++) t[i]=0;
	for(int i=1;i<=n;i++) a[i]=read(),t[a[i]]++;
	int x=0,y=0;
	for(int i=n;i>=1;i--) {
		if((t[x+i]+t[n-i-y])==0) {
			puts("NO");return ;
		}
		if(t[x+i]) {
			t[x+i]--;
			b[i]=1;x++;
		}else{
			t[n-i-y]--;
			b[i]=-1;y++;
		}
	}
	puts("YES");
	for(int i=1;i<=n;i++) c[i]=pii(a[i],i);
	for(int i=1;i<=n;i++) b[i]*=i;
	sort(b+1,b+1+n);
	sort(c+1,c+1+n);
	for(int i=1;i<=n;i++) {
		a[c[i].se]=b[i];
	}
	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	cout<<endl;
}
signed main(){
//	fil();
	int T=read();while(T--) work();	
	return 0;
}

