#include<bits/stdc++.h>

#define ll long long
#define mk make_pair
#define fi first
#define se second

using namespace std;

inline int read(){
	int x=0,f=1;char c=getchar();
	for(;(c<'0'||c>'9');c=getchar()){if(c=='-')f=-1;}
	for(;(c>='0'&&c<='9');c=getchar())x=x*10+(c&15);
	return x*f;
}

const int mod=998244353;
int ksm(int x,ll y,int p=mod){
	int ans=1;y%=(p-1);
	for(int i=y;i;i>>=1,x=1ll*x*x%p)if(i&1)ans=1ll*ans*x%p;
	return ans%p;
}
int inv(int x,int p=mod){return ksm(x,p-2,p)%p;}
mt19937 rnd(time(0));
int randint(int l,int r){return rnd()%(r-l+1)+l;}
void add(int &x,int v){x+=v;if(x>=mod)x-=mod;}
void Mod(int &x){if(x>=mod)x-=mod;}
int cmod(int x){if(x>=mod)x-=mod;return x;}

template<typename T>void cmax(T &x,T v){x=max(x,v);}
template<typename T>void cmin(T &x,T v){x=min(x,v);}

const int N=1e6+5;
const int LG=19;
int n,st[N],ed[N];

struct BIT{
	int c[N];
	void clear(){memset(c,0,sizeof(c));}
	int lowbit(int x){return x&(-x);}
	void Add(int x,int v){for(int i=x;i<=2*n;i+=lowbit(i))c[i]+=v;}
	int qsum(int x){int res=0;for(int i=x;i;i-=lowbit(i))res+=c[i];return res;}
}B;

struct sgt{
	int lz[N<<2];
	#define ls(p) (p<<1)
	#define rs(p) (p<<1|1)
	void pushdown(int p){if(lz[p]!=-1)lz[ls(p)]=lz[rs(p)]=lz[p],lz[p]=-1;}
	void clear(){memset(lz,-1,sizeof(lz));}
	void cov(int l,int r,int c,int ql,int qr,int p){
		if(l<=ql&&qr<=r)return lz[p]=c,void();
		int mid=(ql+qr)>>1;pushdown(p);
		if(l<=mid)cov(l,r,c,ql,mid,ls(p));
		if(r>mid)cov(l,r,c,mid+1,qr,rs(p));
	}
	int qval(int x,int ql,int qr,int p){
		if(ql==qr)return lz[p];
		int mid=(ql+qr)>>1;pushdown(p);
		if(x<=mid)return qval(x,ql,mid,ls(p));
		else return qval(x,mid+1,qr,rs(p));
	}
}seg;

struct Tree{

int fa[N][LG],sum[N][LG],val[N],dep[N];
void addLeaf(int x,int f){
	fa[x][0]=f,dep[x]=dep[f]+1;
	for(int i=1;i<LG;i++)fa[x][i]=fa[fa[x][i-1]][i-1];
}
void setVal(int x,int v){val[x]=v;}
void init(){
	for(int i=1;i<=n;i++){
		sum[i][0]=val[i];
		for(int j=1;j<LG;j++)sum[i][j]=sum[fa[i][j-1]][j-1]+sum[i][j-1];
	}
}
int qsum(int x,int y){ // x = anc(y)
	int res=0;
	// cout<<"qsum "<<x<<" "<<y<<endl;
	for(int i=LG-1;i>=0;i--)if(fa[y][i]>=x)res+=sum[y][i],y=fa[y][i];
	return res;
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	int k=dep[x]-dep[y];
	for(int i=LG-1;i>=0;i--)if(k>=(1<<i))k-=(1<<i),x=fa[x][i];
	if(x==y)return x;
	for(int i=LG-1;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}

}T1,T2,T3;

int dom[N],vl[N],vr[N];
vector<int>dl[N],dr[N];

signed main(void){

	// double St=clock();
	n=read();
	for(int i=1;i<=n;i++)st[i]=read(),ed[i]=read();
	reverse(st+1,st+n+1),reverse(ed+1,ed+n+1);
	
	seg.clear(),seg.cov(1,2*n,0,1,2*n,1);
	for(int i=1;i<=n;i++){
		int tl=seg.qval(st[i],1,2*n,1),tr=seg.qval(ed[i],1,2*n,1);
		cout<<tr<<"to"<<i<<endl;
		T1.addLeaf(i,tl),T2.addLeaf(i,tr);
		dom[i]=T3.LCA(tl,tr),T3.addLeaf(i,dom[i]);
		// cout<<"i = "<<i<<" st,ed = "<<st[i]<<" "<<ed[i]<<" tl,tr = "<<tl<<" "<<tr<<" dom = "<<dom[i]<<endl;

		B.Add(ed[i],1),vl[i]=B.qsum(st[i]-1),vr[i]=B.qsum(ed[i]);
		dl[tl].emplace_back(i),dr[tr].emplace_back(i);

		seg.cov(st[i],ed[i],i,1,2*n,1);
	}
	cout<<endl;	 cout<<"vr = ";for(int i=1;i<=n;i++)

	B.clear();
	for(int i=1;i<=n;i++){
		B.Add(ed[i],1);
		for(int j:dl[i])vl[j]-=B.qsum(st[j]-1);
		for(int j:dr[i]) {
			vr[j]-=B.qsum(ed[j]);cout<<j<<" ";
		}
		cout<<endl;
	}

	 cout<<"vl = ";for(int i=1;i<=n;i++)cout<<vl[i]<<" \n"[i==n];
	for(int i=1;i<=n;i++)T1.setVal(i,vl[i]),T2.setVal(i,vr[i]);
	T1.init(),T2.init();

	int ans=0;
	for(int i=1;i<=n;i++){
		int cnt=T2.qsum(dom[i],i);
		cnt-=T1.qsum(dom[i],i);
		cout<<i<<" "<<cnt<<endl;
		add(ans,inv(cnt));
	}

	cout<<ans<<endl;
	// cout<<"Time = "<<clock()-St<<endl;

	return 0;
}
