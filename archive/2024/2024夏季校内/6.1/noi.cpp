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
#define ld long double
const int N=5e5+5;
const ld eps=1e-10;
char str[N][35];
ld s[N];
ld f[N];
struct node{
	int l,r,p;
}q[N];
ld ksm(ld a,int b) {
	if(b==0) return 1;		
	if(b==1) return a;
	ld s=ksm(a,b/2);
	s=s*s;
	if(b%2==1) s=s*a;
	return s;
} 
int n;
ld L,P;
int pos[N];
ld calc(int l,int r) {
	return ksm(abs(s[r]-s[l]-L-1),P);
}
ld val(int l,int r) {
	return f[l]+calc(l,r);
}
void print(int x) {
	if(!x) return ;
	print(pos[x]);
	for(int i=pos[x]+1;i<=x;i++) {
		printf("%s",str[i]+1);
		if(i!=x) putchar(' ');
		else putchar('\n');
	}
}
void work() {
	n=read(),L=read(),P=read();
	for(int i=1;i<=n;i++) {
		f[i]=pos[i]=0;
		scanf("%s",str[i]+1);
		s[i]=s[i-1]+strlen(str[i]+1)+1;
	}
	int hd,tl;
	q[hd=tl=1]={1,n,0};
	for(int i=1;i<=n;i++) {
		//what trans to i?
		
		while(hd<tl&&q[hd].r<i) ++hd;
		f[i]=val(q[hd].p,i),pos[i]=q[hd].p;
		q[hd].l=i; 
		while(hd<tl&&val(i,q[tl].l)<=val(q[tl].p,q[tl].l)) --tl;
		//binary-search
		int l=q[tl].l,r=n,res=n+1; //最后队列清空（hd=tl），但仍然有元素，实际上找不到。 
		//可能这个区间 i 根本就不优秀 
		while(l<=r) {
			int mid=l+r>>1;
			if(val(i,mid)<=val(q[tl].p,mid)) {
				res=mid,r=mid-1;
			}else{
				l=mid+1;
			}
		}
		if(res<=n) {
			q[tl].r=res-1;
			q[++tl]=node{res,n,i};
		}
	}
	if(f[n]-eps>1e18) {
		puts("Too hard to arrange");
		puts("--------------------");return ;
	}
	cout<<(ll)f[n]<<"\n";
	print(n);
	puts("--------------------");return ;
}
int main(){
	//fil();
	int t=read();while(t--) work();
	return 0; 
}


