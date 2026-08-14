#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second

#include "september.h"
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
mt19937 mt(time(NULL));
#define ull unsigned long long
const int N=1e5+5;
ull rnd[N],sum[N];
int fa[N];
vector<int>s[N];
int a[N][7];
int del[N],tag[N];
int solve(int N, int M, std::vector<int> F, std::vector<std::vector<int>> S) {
	int n=N,m=M;
	for(int i=1;i<=n;i++) s[i].clear(),rnd[i]=sum[i]=fa[i]=del[i]=tag[i]=0;
	for(int i=1;i<F.size();i++) {
		s[F[i]+1].push_back(i+1); 
		fa[i+1]=F[i]+1;
	}
	for(int i=0;i<S.size();i++) {
		for(int j=0;j<S[i].size();j++) {
			a[i+1][j+1]=S[i][j];
		}
	}
	for(int i=1;i<=n;i++) rnd[i]=mt();
	int _sum=0,res=0;
	for(int j=1;j<=n;j++) {
		for(int i=1;i<=m;i++) {
			int x=a[i][j];
			if(i==1) {
				int cnt=0;
				for(int y:s[x]) if(!del[y]) cnt++;
				tag[x]=cnt;
				del[x]=1;
				_sum++;
				if(tag[x]==0) _sum--;//leaf
				if(del[fa[x]]) tag[fa[x]]--;
				if(del[fa[x]]&&tag[fa[x]]==0) _sum--;
			}
			sum[i]+=rnd[a[i][j]];
		}
		int _tag=0;
		for(int i=2;i<=m;i++) {
			if(sum[i]!=sum[i-1]) _tag=1;
		}
		if(_tag==0) {
			if(_sum==0) res++;
		} 
	}
	printf("%d\n",res);
	return 0; 
}
int main(){
	//fil();

	return 0;
}


