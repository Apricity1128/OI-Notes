#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=5e5+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7;
int n,q,t[N],l[N],r[N],x[N];
struct DSU{
	int fa[N];
	DSU(){for(int i=1;i<N;i++)fa[i]=i;}
	int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
	int &operator[](int x){return fa[x];}
};
struct Bit{
	int bit[N];
	int lowbit(int x){return x&(-x);}
	void add(int p,int v){for(;p<=n;p+=lowbit(p))bit[p]+=v;}
	int ask(int p){int ans=0;for(;p;p-=lowbit(p))ans+=bit[p];return ans;}
};
namespace subA{
	DSU L,R;
	Bit b;
	int a[N],d[N];
	void solve(){
		for(int i=1;i<=q;i++){
			if(t[i]==0){
				if(x[i]==0){
					b.add(l[i],1);
					b.add(r[i]+1,-1);
					int ll=R.find(l[i]),rr=R.find(r[i]);
					while(ll!=rr){
						R[ll]=R.find(ll+1);
						ll=R.find(ll+1);
					}
					ll=L.find(l[i]),rr=L.find(r[i]);
					while(ll!=rr){
						L[rr]=L.find(rr-1);
						rr=L.find(rr-1);
					}
				}else{
					int ll=R.find(l[i]),rr=L.find(r[i]);
					if(rr==ll+2){
						a[ll+1]=1;
					}
					if(ll+1==r[i])a[r[i]]=1;
					if(l[i]+1==rr)a[l[i]]=1;
				}
			}else{
				if(a[x[i]])cout<<1<<'\n';
				else if(b.ask(x[i]))cout<<0<<'\n';
				else cout<<'?'<<'\n';
			}
		}
	}
}
namespace subB{
	Bit b;
	set<int> v[N];
	void solve(){
		for(int i=1;i<=q;i++){
			if(t[i]==0){
				if(x[i]==0){
					b.add(l[i],1);
					b.add(r[i]+1,-1);
				}else{
					v[l[i]].insert(r[i]);
				}
			}else{
				if(b.ask(x[i])){
					cout<<0<<'\n';
					continue;
				}
				for(int l=x[i];l>=max(1ll,x[i]-16);l--){
					for(int r:v[l]){
						if(r<x[i])continue;
						bool is=1;
						for(int p=l;p<=r;p++){
							if(p==x[i])continue;
							if(!b.ask(p)){
								is=0;break;
							}
						}
						if(is){
							cout<<1<<'\n';
							goto End;
						}
					}
				}
				cout<<'?'<<'\n';
				End:;
			}
		}
	}
}
namespace subC{
	DSU L,R;
	Bit b;
	int a[N],d[N];
	void solve(){
		vector<pii> x1;
		for(int i=1;i<=q;i++){
			if(t[i]==0){
				if(x[i]==0){
					b.add(l[i],1);
					b.add(r[i]+1,-1);
					int ll=R.find(l[i]),rr=R.find(r[i]);
					while(ll!=rr){
						R[ll]=R.find(ll+1);
						ll=R.find(ll+1);
					}
					ll=L.find(l[i]),rr=L.find(r[i]);
					while(ll!=rr){
						L[rr]=L.find(rr-1);
						rr=L.find(rr-1);
					}
				}else{
					x1.pb(mp(l[i],r[i]));
				}
			}else{
				if(b.ask(x[i]))cout<<0<<'\n';
				else{
					for(pii p:x1){
						int ll=R.find(p.fi),rr=L.find(p.se);
						if((rr==ll+2&&ll+1==x[i])||(ll==x[i]&&rr==x[i]+1)||(ll+1==x[i]&&rr==x[i])){
							cout<<1<<'\n';
							goto End;
						}
					}
					cout<<'?'<<'\n';
					End:;
				}
			}
		}
	}
}
signed main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n>>q;
	vector<int> xx;
	for(int i=1;i<=q;i++){
		cin>>t[i];
		if(t[i]==0)cin>>l[i]>>r[i]>>x[i],xx.pb(x[i]);
		else cin>>x[i];
	}
	bool A=1,B=1;
	for(int i=1;i<xx.size();i++){
		if(xx[i-1]==1&&xx[i]==0){
			A=0;
			break;
		}
	}
	for(int i=1;i<=q;i++){
		if(t[i]==0&&x[i]==1&&r[i]-l[i]+1>15){
			B=0;
			break;
		}
	}
	int cntC=0;
	for(int i=1;i<=q;i++){
		if(t[i]==0&&x[i]==1)cntC++;
	}
	if(A)subA::solve();
	else if(B)subB::solve();
	else if(cntC<=20)subC::solve();
	else subC::solve();
	return 0;
}
/*
6 9
0 4 5 0
1 5
1 6
0 4 6 1
1 6
0 2 5 1
0 2 2 0
1 3
1 2
*/
