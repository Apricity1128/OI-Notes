#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=2e5+5;
int a[N];
void work() {
	int n=read();
	int num=2,cnt=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
		if(a[i]%(i+1)!=0) {
			cnt++;
		}else{
			if(a[i]%num!=0) {
				cnt++;
			}else{
				puts("NO");return ;
			}
		}
//		cout<<i<<" "<<num<<endl;
		num=num*(i+2)/__gcd(num,i+2);
		if(num>1e10) {
			puts("YES");return ;
		}
	}
	puts("YES");
}
signed main() {
//	fil();
	int T=read();while(T--) work();
	return 0;
}

