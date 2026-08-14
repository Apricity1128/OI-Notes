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
//	freopen("data.out","w",stdout);
}
const int N=5e5+5;
int a[N];
//97821219471118
signed main(){
//	fil();
//	cout<<__gcd(59161962579511 ,39362244)<<endl;
	int n=read(),k=read();
//	cout<<n<<endl;
	for(int i=1;i<=k;i++) {
		a[i]=read();
	}
//	sort(a+1,a+1+k);cout<<a[k-1];
	set<int>st;
	int c=__gcd(a[k],n);
	cout<<c<<endl;
	for(int i=1;i<k;i++) {
		st.insert(a[i]%c);
	}
	cout<<st.size()<<endl;
	int cnt=0;
	cout<<(n)/c<<endl;
	for(int x:st) {
		cnt+=(n-x+c-1)/c;
	}
	cout<<cnt<<endl;
	return 0;
}
//gcd:9840561	
