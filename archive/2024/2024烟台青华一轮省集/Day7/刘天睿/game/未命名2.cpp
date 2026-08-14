#include <bits/stdc++.h>
#define ll long long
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
const int N=2e5+5;
int a[N];
void work() {
	int n=read(),x=read();
	int sum=(x-val);
	for(int i=2;i*i<=sum;i++) {
		if(sum%i==0) {
			if(i*i!=sum) {
				if(i%2==0&&(i<=2*val-2)) cnt++;
				if((sum/i)%2==0) cnt++;
			}
			else {
				if(i%2==0) cnt++;
			}
		}
	}
}
int main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

