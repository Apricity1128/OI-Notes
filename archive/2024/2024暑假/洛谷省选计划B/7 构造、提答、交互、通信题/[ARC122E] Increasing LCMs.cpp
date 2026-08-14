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
const int N=105;
int a[N],b[N];
int lcm(int a,int b){
	return a/__gcd(a,b)*b;
}
void work(int n) {
	if(n==1) {
		b[1]=a[1];
		return ;
	}
	for(int i=1;i<=n;i++) {
		int res=1;
		for(int j=1;j<=n;j++) {
			if(i==j) continue;
			res=lcm(res,__gcd(a[i],a[j]));
		}		
		if(res<a[i]) {
			b[n]=a[i];
			for(int j=i;j<=n-1;j++) a[j]=a[j+1];
			work(n-1);
			return ;
		}
	}
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	work(n);
	if(b[1]) {
		puts("Yes");
		for(int i=1;i<=n;i++) cout<<b[i]<<" ";
		cout<<endl;
		return 0;
	}
	puts("No");
	return 0;
}
