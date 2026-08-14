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
const int N=5e+5+500;
int n,q;
struct fenwick{
	int t[N];
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=n) {
			t[x]^=k;
			x+=lowbit(x);
		}
	}
	int query(int l,int r) {
		int ans=0;
		l--;
		while(l) {
			ans^=t[l];l-=lowbit(l);
		}
		while(r) {
			ans^=t[r];r-=lowbit(r);
		}
		return ans;
	} 
}t1,t2;
int a[N];
int main(){
	//fil();
	n=read(),q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i+=2) {
		t1.upd(i,a[i]);
	}
	for(int i=2;i<=n;i+=2) {
		t2.upd(i,a[i]);
	}
	for(int i=1;i<=q;i++) {
		int op=read(),x=read(),y=read();
		if(op==1) {
			if(x%2==1) {
				t1.upd(x,a[x]);
				t1.upd(x,y);
				a[x]=y;
			}else{
				t2.upd(x,a[x]);
				t2.upd(x,y);
				a[x]=y;
			}
		} else {
			if((y-x+1)%2==1) {
				if(x%2==1) {
					printf("%d\n",t1.query(x,y)); 
				}else{
					printf("%d\n",t2.query(x,y));
				}
			}else{
				puts("0");
			}
		}
	} 
	return 0;
}

