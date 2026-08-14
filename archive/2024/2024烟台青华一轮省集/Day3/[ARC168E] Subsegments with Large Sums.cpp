#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=1e5+500;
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
bool check(int x) {
	int L=1,R=n;
	while(L<=R) {
		
	}
}
int main() {
//	fil();
	n=read(),k=read(),s=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int L=1,R=n,res=0;
	while(L<=R) {
		int mid=(l+r)>>1;
		if(check(mid)) {
			res=mid;
			L=mid+1;
		}else{
			R=mid-1;
		}
	} 
	return 0;
}

