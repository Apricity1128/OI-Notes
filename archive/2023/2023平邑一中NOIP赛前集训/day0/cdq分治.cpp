#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,k;
const int N=1e5+500;
struct BIT{
	#define lowbit(x) (x&-x)
	int t[N];
	void add(int x,int k){
		while(x<=k) {
			t[x]+=k;
			x+=lowbit(x);
		}
	}
	int query(int x){
		int ans=0;
		while(x) {
			ans+=t[x];
			x-=lowbit(x);
		}
		return ans;
	}
}t;
#define mid (l+r>>1)
struct node{
	int a,b,c;
}s[N];
bool cmp(node a,node b){
	return a.a<b.a;
}
bool cmp2(node a,node b) {
	return a.b<b.b;
}
int res[N];
void solve(int l,int r){
	cout<<l<<" "<<r<<endl;
	if(l==r) {
		return ;			
	}
	solve(l,mid);
	solve(mid+1,r);
	sort(s+l,s+mid+1,cmp2);
	sort(s+mid+1,s+r+1,cmp2);
	int p1=l,p2=mid+1;
	while(p1<=mid&&p2<=r) {
		while(s[p1].b<=s[p2].b) {
			t.add(s[p1].c,1);
			p1++;
		}
		res[p2]+=t.query(s[p2].c);
		p2++;
	}
	for(int i=l;i<=p1;i++) t.add(s[p1].c,-1);	
	cout<<"?\n";
	return ;
}
int A[N],B[N],C[N];
int main(){
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		s[i].a=read(),s[i].b=read(),s[i].c=read();
		A[i]=s[i].a;
		B[i]=s[i].b;
		C[i]=s[i].c;
	}
	sort(s+1,s+1+n,cmp);
	sort(A+1,A+1+n);sort(B+1,B+1+n);sort(C+1,C+1+n);
	int t1=unique(A+1,A+1+n)-A-1,t2=unique(B+1,B+1+n)-B-1,t3=unique(C+1,C+1+n)-C-1;
	for(int i=1;i<=n;i++) {
		s[i].a=lower_bound(A+1,A+t1+1,s[i].a)-A,s[i].b=lower_bound(B+1,B+t2+1,s[i].b)-B,s[i].c=lower_bound(C+1,C+t3+1,s[i].c)-C;
	}
	solve(1,n);
	for(int i=1;i<=n;i++) {
		printf("%d\n",res[i]);
	}
	return 0;
}

