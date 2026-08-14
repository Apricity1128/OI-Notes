#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+100;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1ll)+(h<<3ll)+c-'0';
		c=getchar();
	}
	return h;
}
void file(){
	freopen("censor2.in","r",stdin);
	freopen("censor.out","w",stdout);
}
int s[N];
#define ls(x) (x*2)
#define rs(x) (x*2+1)
int n,q,a,b,c;
const int INF=0x3f3f3f3f;
struct SEG{
	int t[N*4],color,pos1[N*4],pos2[N*4];
	void push_up(int p) {
		t[p]=t[ls(p)]+t[rs(p)];
		pos1[p]=min(pos1[ls(p)],pos1[rs(p)]);
		pos2[p]=max(pos2[ls(p)],pos2[rs(p)]);
		return ;
	}
	void build(int p,int l,int r){
		if(l==r) {
			t[p]=(s[l]==color);
			pos1[p]=((s[l]==color)?l:INF);
			pos2[p]=((s[l]==color)?l:-INF);
			return ;
		}
		int mid=l+r>>1;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p); 
	}
	int find1(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) return pos1[p];
		int mid=(l+r)/2;
		//x=1:first,x=0:last
		int ans=INF;
		if(nl<=mid) ans=min(ans,find1(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=min(ans,find1(rs(p),mid+1,r,nl,nr));
		return ans;
	}
	int find2(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) return pos2[p];
		int mid=(l+r)/2;
		int ans=-INF;
		if(nl<=mid) ans=max(ans,find2(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=max(ans,find2(rs(p),mid+1,r,nl,nr));
		return ans;
	}
	void update(int p,int l,int r,int x,int k){
		if(l==r) {
			t[p]=k;
			if(k==0) pos1[p]=INF,pos2[p]=-INF;
			else pos1[p]=pos2[p]=l;
			return ;
		}
		int mid=(l+r)/2;
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		int mid=(l+r)/2,ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
}t1,t2,t3;
signed main(){
	file();
	cin>>n>>q>>a>>b>>c;
	for(int i=1;i<=n;i++) {
		s[i]=read();		
	}
	t1.color=a,t2.color=b,t3.color=c;
	t1.build(1,1,n),t2.build(1,1,n),t3.build(1,1,n);
	int pos1=t1.find1(1,1,n,1,n),pos2;
		if(pos1==INF) {
			pos2=t2.find1(1,1,n,1,n);
		}else{
			pos2=t2.find1(1,1,n,pos1,n);
		}
		int pos3=t3.find2(1,1,n,1,n),pos4;
		if(pos3==-INF){
			pos4=t2.find2(1,1,n,1,n);
		}else{
			pos4=t2.find2(1,1,n,1,pos3);
		}		
		int a1,a2,a3;
		if(pos2>=INF) a1=0;
		else a1= t3.query(1,1,n,pos2,n);
		
		if(pos4<=-1) a3=0; 
		else a3=t1.query(1,1,n,1,pos4);
		if(pos1>=INF||pos3<=-1) {
			a2=0;
		}else{
			a2=t2.query(1,1,n,pos1,pos3);
		}
		cout<<a1<<" "<<a2<<" "<<a3<<" "<<endl;
		int val=min(min(a1,a2),a3);
		cout<<val<<endl;
		
	for(int i=1;i<=q;i++) {
		int x=read(),v=read();
		if(s[x]==a) t1.update(1,1,n,x,0);
		if(s[x]==b) t2.update(1,1,n,x,0);
		if(s[x]==c) t3.update(1,1,n,x,0);
		if(v==a) t1.update(1,1,n,x,1);
		if(v==b) t2.update(1,1,n,x,1);
		if(v==c) t3.update(1,1,n,x,1);		

		s[x]=v;
		
		int pos1=t1.find1(1,1,n,1,n),pos2;
		if(pos1==INF) {
			pos2=t2.find1(1,1,n,1,n);
		}else{
			pos2=t2.find1(1,1,n,pos1,n);
		}
		int pos3=t3.find2(1,1,n,1,n),pos4;
		
		if(pos3==-INF){
			pos4=t2.find2(1,1,n,1,n);
		}else{
			pos4=t2.find2(1,1,n,1,pos3);
		}		
		
		int a1,a2,a3;
		if(pos2>=INF) a1=0;
		else a1= t3.query(1,1,n,pos2,n);
		
		if(pos4<=-1) a3=0; 
		else a3=t1.query(1,1,n,1,pos4);
		if(pos1>=INF||pos3<=-1) {
			a2=0;
		}else{
			a2=t2.query(1,1,n,pos1,pos3);
		}
		int val=min(min(a1,a2),a3);
		cout<<val<<endl;
	}
	
	return 0;
}
/*
9 12 1 2 3 
2 1 6 2 3 1 2 1 3 
4 1
4 2
2 2
5 1
1 2
6 2
5 3
2 1
1 1
5 1
6 2
7 2
*/

