#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
int a[N],cnt[N];
void work() {
	int n=read(),tag=0,maxx=0;
	for(int i=0;i<=n;i++) cnt[i]=0;
	for(int i=1;i<=n;i++) a[i]=read(),maxx=max(maxx,a[i]),cnt[a[i]]++;
	
	for(int i=0;i<n;i++) {
		if(cnt[i]==0) {
			cout<<i<<endl;
			return ;
		}
		if(cnt[i]==1&&tag==0) {
			tag=1;
		}
		else if(cnt[i]==1&&tag==1) {
			cout<<i<<endl;
			return ;
		}
	}
	cout<<maxx+1<<endl;	
	
} 
signed main(){
	//fil();
	srand(time(0));
	int T=read();
	while(T--) work();
	return 0;
}

