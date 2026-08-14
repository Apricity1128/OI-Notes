#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
struct SEG{
	int sum,ls,rs;
}t[N*32];
int a[N],pos[N],c[N];
int b[N],rt[N];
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
	freopen("manage.in","r",stdin);
	freopen("manage.out","w",stdout);
	cin>>n;
	m=read();
	for(int i=1;i<=m;i++) {
		a[i]=read();
	} 
	for(int i=m;i>=1;i--) {
		if(!last[a[i]]) b[i]=m+1;
		else b[i]=last[a[i]];
		last[a[i]]=i;
	}
	for(int i=1;i<=m;i++) {
//		cout<<b[i]<<" ";
	}
	for(int i=1;i<=m;i++) {
		rt[i]=modify(rt[i-1],1,m+1,b[i]);
	}
	for(int i=1;i<=m;i++){
		if(pos[a[i]]!=0) {
			//add 1 from 1 to differ-from pos[a[i]]+1 to i-1
			
			int r=i,l=pos[a[i]];
			int k=r-l+1-query(rt[l-1],rt[r],1,m+1,r);
//			cout<<k<<endl;
//			for(int j=1;j<=n;j++) {
//				d[j]
//			}
			c[1]+=1;
			c[k]-=1;
		}else{
			c[1]++;
		}
		pos[a[i]]=i;
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		ans+=c[i];
		cout<<ans<<" ";
	}
	return 0;
}
