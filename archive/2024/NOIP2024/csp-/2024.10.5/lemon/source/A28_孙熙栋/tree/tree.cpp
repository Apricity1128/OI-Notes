#include<bits/stdc++.h>
#define rd read()
#define ll long long
#define for_(a,b,c) for(int a=b;a<=c;++a)
using namespace std;
	int T,n,m;
	const int N=2e5+10,M=1e6+10;
	struct edge{
		int x,y,val;
	}e[M];
	struct node{
		int to,val;
	};
	vector<node>v[N];
	bool cmp(edge a,edge b){
		return a.val<b.val;
	}
	int fa[N];
	int find(int x){
		if(fa[x]==x)return x;
		return fa[x]=find(fa[x]);
	}
	bool flag;
	int sum,sum_;
	bool vis[N];
	void dfs(int x,int pa){
//		cout<<x<<endl;
		vis[x]=true;
		for_(i,0,v[x].size()-1){
			int y=v[x][i].to,val=v[x][i].val;
			if(vis[y]||y==pa)continue;
			sum_+=val;
			dfs(y,x);
		}
	}
	void work1(){
		int tot=0;
		sum=0;
		for_(i,1,m){
			int ancx=find(e[i].x),ancy=find(e[i].y);
			if(ancx!=ancy){
				fa[ancx]=ancy;
				++tot;
				sum+=e[i].val;
			}
			if(tot==n-1)break;
		}
		for_(i,1,n){
			sum_=0,flag=false;
			memset(vis,0,sizeof(vis));
//			if(i==2)cout<<"#############\n";
			dfs(i,0);
			
			if(sum_>sum){
				printf("0");
			}
			else printf("1");
		}
		cout<<endl;
	}
	void workA(){
		for_(i,1,n)printf("1");
		cout<<endl;
	}
	inline ll read(){ll d=0,f=0;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=1;ch=getchar();}while(ch<='9'&&ch>='0'){d=(d<<1)+(d<<3)+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	T=rd;
	while(T--){
		n=rd,m=rd;
		for_(i,1,n)fa[i]=i,v[i].clear(),vis[i]=0;
		for_(i,1,m){
			int x=rd,y=rd;
			e[i]=(edge){x,y,i};
		}
		for_(i,1,m){
			v[e[i].x].push_back((node){e[i].y,e[i].val});
			v[e[i].y].push_back((node){e[i].x,e[i].val});
		}
		if(n<=5000){work1();continue;}
		if(n==m){workA();continue;}
		
	}
	
	return 0;
}
