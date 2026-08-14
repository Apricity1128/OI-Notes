#include <bits/stdc++.h>
#define ll long long
#define db if(0)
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
const int N=2055;
int n,m;
struct fenwick{
	#define lowbit(x) (x&-x)
	int t[N][N];
	void upd(int x,int y,int k) {
		for(int i=x;i<=n;i+=lowbit(i)) {
			for(int j=y;j<=m;j+=lowbit(j)) {
				t[i][j]+=k;
			}
		}
	}
	int query(int x,int y) {
		int ans=0;
		for(int i=x;i;i-=lowbit(i)) {
			for(int j=y;j;j-=lowbit(j)) {
				ans+=t[i][j];
			}
		}
		return ans;
	}
}t1,t2,t3,t4;
inline void modify(int x,int y,int k) {
	t1.upd(x,y,k);t2.upd(x,y,k*x);t3.upd(x,y,k*y),t4.upd(x,y,k*x*y);
}
inline int query(int x,int y) {
	return t1.query(x,y)*(x*y+x+y+1)-t2.query(x,y)*(y+1)-t3.query(x,y)*(x+1)+t4.query(x,y);
}
int main(){
	//fil();
	n=read(),m=read();
	char t;
	while(~scanf(" %c",&t)) {
		int a=read(),b=read(),c=read(),d=read();
		if(t=='L') {
			int k=read();
			modify(a,b,k),modify(c+1,d+1,k);
			modify(a,d+1,-k),modify(c+1,b,-k);
		}
		else{
			printf("%d\n",query(a-1,b-1)+query(c,d)-query(a-1,d)-query(c,b-1));
		}
	}
	return 0;
}

