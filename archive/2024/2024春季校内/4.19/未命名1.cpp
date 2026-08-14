#include <bits/stdc++.h>
#define ll long long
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
const int N=1e5+55;
int L,P;
int s[N];
char c[N];
int f[N];
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s;
	if(b%2==1) s=s*a;
	return s;
}
int calc(int x,int y) {
	return f[x]+ksm(s[x]-s[y]+(i-j-1)-L,P);
}
struct node{
	int j,l,r;
}d[N];
void work() {
	n=read(),L=read(),P=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",c);s[i]=s[i-1]+strlen(c);
	}
	h=1,t=1;
	for(int i=1;i<=n;i++) {
		while(h<t&&d[h].r<i) h++;d[h].l=i;
		while(h<t&&calc(d[t].j,d[t].l)<calc(i,d[t].l)) t--;
		int l=d[t].l,r=d[t].r+1,pos=0,mid;
		f[i]=calc(d[t].j,i);
		t[i]=d[t].j;
		while(l<=r) {
			mid=l+r>>1;
			if(calc(mid,d[t].j)>calc(mid,i)) { //
				res=mid;
				l=mid+1;
			}else{
				r=mid-1;
			}
		}
		d[t].r=pos-1;
		d[++t]=node{i,pos,n};
	}
	if(f[n]>1e18) {
		puts("Too hard to arrange");
	}else{
		cout<<f[n]<<endl;
		for(int i=1;i<=n;i++) printf("%lld ",(long long)t[i]);
	}
	puts("") 
}
signed main(){
	//fil();
	int T=read();
	while(T--) {
		work(); 
	} 
	return 0;
}
