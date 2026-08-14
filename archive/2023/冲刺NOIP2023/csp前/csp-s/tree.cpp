#include <bits/stdc++.h>
using namespace std;
#define ll long long
int read(){	//tag
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-')*(-1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e5+100;
int n;
struct node{
	int a,b,c,tim;
}f[N];
vector<int>s[N];
int mid;
void dfs(int x,int fa){
	
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
	}
}
int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		int a=read(),b=read(),c=read();
		f[i]=node{a,b,c};
	}
	for(int i=1;i<=n;i++) {
		//c_i=0:ceil:a/max(b_i,1)
		tim[i]=ceil((db)(f[i].a)/(db)(max(f[i].b,1)));
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs(1,0);
	
	while() 
	return 0;
}
/*
赵老师，我想问一下，我在南外一个多月也打了30多场模拟赛了，算上暑假的加起来也得有五十多场了，感觉自己在做正式比赛题的时候还是容易放不下一道题。就是如何

*/
