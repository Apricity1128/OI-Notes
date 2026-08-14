#include <bits/stdc++.h>
using namespace std;
const int N=1e6+100;
struct SEG{
	int sum,ls,rs;
}t[N*32];
int a[N],b[N],rt[N];
int n,m,cnt;
int modify(int pre,int l,int r,int k){
	int p=++cnt;
	t[p].sum=t[pre].sum+1; // 
	t[p].ls=t[pre].ls,t[p].rs=t[pre].rs;
	if(l==r) {
		return p; // 
	}
	int mid=(l+r)/2;
	if(k<=mid) t[p].ls=modify(t[pre].ls,l,mid,k);  // 
	else t[p].rs=modify(t[pre].rs,mid+1,r,k);
	return p;
}
int query(int u,int v,int l,int r,int k){
	if(1<=l&&r<=k) {
		return t[v].sum-t[u].sum;  // 
	}
	int x=t[t[v/**/].ls].sum-t[t[u/**/].ls].sum,mid=(l+r)/2,ans=0; 
	if(1<=mid) ans+=query(t[u].ls,t[v].ls,l,mid,k);
	if(mid<k) ans+=query(t[u].rs,t[v].rs,mid+1,r,k); // 
	return ans;
}
int last[N];
inline int read(){
    int x=0,f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
    while(isdigit(ch)){x=(x<<3)+(x<<1)+(ch&15);ch=getchar();}
    return x*f;
}
int main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);
	cin>>n;
	for(int i=1;i<=n;i++) {
		a[i]=read();
	} 
	for(int i=n;i>=1;i--) {
		if(!last[a[i]]) b[i]=n+1;
		else b[i]=last[a[i]];
		last[a[i]]=i;
	}
//	for(int i=1;i<=n;i++) cout<<b[i]<<" ";
//	cout<<endl;
	cin>>m;
	for(int i=1;i<=n;i++) {
		rt[i]=modify(rt[i-1],1,n+1,b[i]);
	}
	for(int i=1;i<=m;i++        ) {
		int l=read(),r=read(),k;
		printf("%d\n",r-l+1-query(rt[l-1],rt[r],1,n+1,r));                                  
	}             
//		cout<<"\n";
	return 0;
}
