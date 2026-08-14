#include <bits/stdc++.h>
#define ll long long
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
	freopen("tinyds.in","r",stdin);
	freopen("tinyds.out","w",stdout);
}
namespace seg{
	#define mid (l+r>>1)
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p) {
		t[p]=min(t[ls(p)],t[rs(p)]);
	}
	void 
}
void work() {
	int n=read();
	for(int i=1;i<=n;i++) s[i].a=read(),s[i].b=read(),s[i].c=read(),s[i].d=read(),A[i]=s[i].a,B[i]=s[i].b;
	sort(A+1,A+1+n);sort(B+1,B+1+n);
	int tot1=unique(A+1,A+1+n)-A-1,tot2=unique(B+1,B+1+n)-B-1;
	for(int i=1;i<=n;i++) {
		s[i].a=lower_bound(A+1,A+1+tot,s[i].a),s[i].b=lower_bound(B+1,B+1+tot,s[i].b);
	}
	for(int r=n;r>=1;r--) {
		
	}
	
}
int main(){
	//fil();
	return 0;
}

