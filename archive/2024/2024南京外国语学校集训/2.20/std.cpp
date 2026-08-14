#include<bits/stdc++.h>
#define INF 1e18
using namespace std;
typedef long long ll;
const int Bl=325;
const int N=1e5+5;
ll A[N],B[N];

inline int lowbit(int x){return x&-x;}
void add(int x,int k){for(int i=x;i<N;i+=lowbit(i))A[i]+=k,B[i]+=k*(x-1);}
ll sum(int x){ll ans=0;for(int i=x;i>0;i-=lowbit(i))ans+=x*A[i]-B[i];return ans;}

ll tg[Bl],Sum[N];
int a[N],id[N],L[N],R[N],sz[N],Len[N];
int conv[Bl][N],stk[N];
int n,m,len;
inline double getk(int x,int y){return (double)(Sum[x]-Sum[y])/(x-y);} 
inline void build(int x){ 
	int top=0;
	stk[++top]=L[x];
	for(int i=L[x]+1;i<=R[x];i++){
		while(top>=2&&getk(stk[top-1],stk[top])<getk(stk[top-1],i))top--;
		stk[++top]=i; 
	}
	sz[x]=top;
	stk[++top]=n+1;
	for(int i=0;i<=top+1;i++)conv[x][i]=stk[i];
}
inline ll calc(int b,int x){  //b:block x:conv in block 's id 
	if(x==0||x==n+1)return -INF;
	return Sum[x]+(x-L[b]+1)*tg[b];  //x-L[b]+1:rank 
}

inline ll find(int x){ //binory-search x:id of block =
	int l=1,r=sz[x];
	int ans;
	while(l<=r){
		int mid=l+r>>1;
		ll a=calc(x,conv[x][mid-1]),b=calc(x,conv[x][mid]),c=calc(x,conv[x][mid+1]);
		if(a<b&&b<c)l=mid+1;
		else if(a>b&&b>c)r=mid-1;
		else return b;
	}
}
inline void rebuild(int x){
	Sum[L[x]]=a[L[x]];
	for(int i=L[x]+1;i<=R[x];i++)Sum[i]=Sum[i-1]+a[i];
	build(x);
}
inline void modify(int l,int r,int k){
	add(l,k);add(r+1,-k);
	int sid=id[l],eid=id[r];
	if(sid==eid){
		for(int i=l;i<=r;i++)a[i]+=k;
		rebuild(id[l]);
		return;
	}
	for(int i=l;i<=R[sid];i++)a[i]+=k;
	for(int i=L[eid];i<=r;i++)a[i]+=k;
	rebuild(sid);rebuild(eid);
	for(int i=sid+1;i<eid;i++)tg[i]+=k;
}
inline ll query(int l,int r){
	ll ans=-INF;
	ll res=sum(l-1);
	int sid=id[l],eid=id[r];
	if(sid==eid){
		for(int i=l;i<=r;i++)res+=a[i]+tg[sid],ans=max(ans,res);
		return ans;
	}
	for(int i=l;i<=R[sid];i++)res+=a[i]+tg[sid],ans=max(ans,res);
	for(int i=sid+1;i<eid;i++)ans=max(ans,res+find(i)),res+=Sum[R[i]]+tg[i]*Len[i];
	for(int i=L[eid];i<=r;i++)res+=a[i]+tg[eid],ans=max(ans,res);
	return ans;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("std.out","w",stdout);
}
int main(){
	fil();
	cin>>n;
//	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	len=sqrt(n);
	for(int i=1;i<=n;i++){
		cin>>a[i];
		id[i]=(i-1)/len+1;Len[id[i]]++;
		add(i,a[i]);add(i+1,-a[i]);
	}
	int num=n/len;
	if(n%len)num++;
	for(int i=1;i<=num;i++)L[i]=(i-1)*len+1,R[i]=i*len;R[num]=n;
	for(int i=1;i<=num;i++)rebuild(i);
	cin>>m;
	for(int i=1,op,l,r,x;i<=m;i++){
		cin>>op;
		if(op){
			cin>>l>>r;
			cout<<query(l,r)<<endl;
		}else{
			cin>>l>>r>>x;
			modify(l,r,x);
		}	
	}
}
