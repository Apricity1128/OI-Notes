#include<cstdio>
#include<vector>
#include<queue>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<ctime>
#include<random>
#include<assert.h>
#define pb emplace_back
#define mp make_pair
#define fi first
#define se second
#define dbg(x) cerr<<"In Line "<< __LINE__<<" the "<<#x<<" = "<<x<<'\n'
#define dpi(x,y) cerr<<"In Line "<<__LINE__<<" the "<<#x<<" = "<<x<<" ; "<<"the "<<#y<<" = "<<y<<'\n'
#define DE(fmt,...) fprintf(stderr, "Line %d : " fmt "\n",__LINE__,##__VA_ARGS__)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int>pii;
typedef pair<ll,int>pli;
typedef pair<ll,ll>pll;
typedef pair<int,ll>pil;
typedef vector<int>vi;
typedef vector<ll>vll;
typedef vector<pii>vpii;
typedef vector<pll>vpll;
template<typename T>T cmax(T &x, T y){return x=x>y?x:y;}
template<typename T>T cmin(T &x, T y){return x=x<y?x:y;}
template<typename T>
T &read(T &r){
	r=0;bool w=0;char ch=getchar();
	while(ch<'0'||ch>'9')w=ch=='-'?1:0,ch=getchar();
	while(ch>='0'&&ch<='9')r=r*10+(ch^48),ch=getchar();
	return r=w?-r:r;
}
template<typename T1,typename... T2>
void read(T1 &x,T2& ...y){read(x);read(y...);}
#define flh fflush(stdout);
vi query(int x){
	cout<<"? "<<x<<'\n';flh;
	vi vec;int k;read(k);
	for(int i=1,x;i<=k;i++)read(x),vec.pb(x);
	return vec;
}
const int N=(1<<12)+10;
int n;
int fa[N];
vi eg[N];
vi getLine(){
	eg[1]=query(1);
	vi L,R;L.pb(1);R.pb(1);
	int x=eg[1][0];
	auto go=[&](vi &vec){
		while(1){
			eg[x]=query(x);
			vec.pb(x);
			if(eg[x].size()==1)break;
			int o=0;
			while(eg[x][o]==vec[(int)vec.size()-2])++o;
			x=eg[x][o];
		}
	};
	go(R);
	if(eg[1].size()>1){
		x=eg[1][1];
		go(L);
	}
	vi vec;L.erase(L.begin());
	reverse(L.begin(),L.end());
	vec.insert(vec.end(),L.begin(),L.end());
	vec.insert(vec.end(),R.begin(),R.end());
	return vec;
}
int solve(int _){
	n=_;
	if(n==3){
		int s=1;
		eg[s]=query(s);
		if(eg[s].size()==2)return s;
		int x=eg[s][0];
		eg[x]=query(x);
		if(eg[x].size()==2)return x;
		if(eg[x].size()==1)swap(s,x);
		int y=eg[x][0]==s?eg[x][1]:eg[x][0];
		eg[y]=query(y);
		if(eg[y].size()==2)return y;
		for(int i=0;i<=2;i++)if(eg[x][i]!=s&&eg[x][i]!=y)return eg[x][i];
		return -1;
	}
	if(n==4){
		eg[1]=query(1);
		if(eg[1].size()==2)return 1;
		if(eg[1].size()==1){
			int x=eg[1][0],y=0;
			eg[x]=query(x);
			for(auto i:eg[x])if(i!=1&&(eg[i]=query(i)).size()==3)y=i;
			eg[y].erase(find(eg[y].begin(),eg[y].end(),x));
			if(query(eg[y][0]).size()==2)return eg[y][0];
			return eg[y][1];
		}
		int x=0;
		for(auto i:eg[1]){
			eg[i]=query(i);
			if(eg[i].size()==2)return i;
			if(eg[i].size()==3)x=i;
		}
		eg[x].erase(find(eg[x].begin(),eg[x].end(),1));
		if(query(eg[x][0]).size()==2)return eg[x][0];
		return eg[x][1];
	}
	vi line=getLine();
	int d=(line.size()+1)/2,x=line[line.size()/2];
	if(d==n)return x;
	int ls=x,rs=0;
	x=eg[x][0]^eg[x][1]^eg[x][2]^line[line.size()/2+1]^line[line.size()/2-1];
	d++;
	while(d<n-2){
		vi vec;
		int lst=ls,y=ls;
		while(1){
			vec.pb(x);
			eg[x]=query(x);
			if(eg[x].size()==2)return x;
			if(eg[x].size()==1)break;
			int o=0;
			while(eg[x][o]==lst)++o;
			lst=x;
			x=eg[x][o];
		}
		int dt=((int)vec.size()-d)/2+1;
		d+=dt;
		--dt;
		x=vec[dt];
		if(dt==0)ls=y;
		else ls=vec[dt-1];
		rs=vec[dt+1];
		int tmp=x;
		x=eg[x][0]^eg[x][1]^eg[x][2]^ls^rs;
		ls=tmp;
	}
	if(d==n)return x;
	fa[x]=ls;
	vi now,to;now.pb(x);
	for(int o=d;o<n;o++){
		for(auto i:now){
			eg[i]=query(i);
			if(eg[i].size()==2)return i;
			for(auto j:eg[i])if(j!=fa[i])to.pb(j),fa[j]=i;
		}
		swap(now,to);
		vi().swap(to);
	}
	int len=now.size();
	for(int i=0;i<len-1;i++)
		if(query(now[i]).size()==2)
			return now[i];
	return now[len-1];
	return x;
}
int main(){
	int T;read(T);
	while(T--){
		int h;read(h);
		int t=solve(h);
		cout<<"! "<<t<<'\n';
		flh;
	}
	return 0;
} 
