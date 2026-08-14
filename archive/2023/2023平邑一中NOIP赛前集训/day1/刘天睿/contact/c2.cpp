#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("contact.in","r",stdin);
	freopen("contact.out","w",stdout);
}
const int N=1e5+100;
vector<int>s[N],t[N];
int n,k;
struct node{
	int val,id;
};
node a[N];
bool cmp(node a,node b){
	return a.val>b.val;
}
int v[N];
bool cmp2(int x,int y){
	return v[x]>v[y]; //v? <or > same
}
int vis[N];
signed main(){
	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) a[i].val=read(),a[i].id=i,v[i]=a[i].val;
	for(int i=1;i<=k;i++) {
		int slen=read();
		for(int j=1;j<=slen;j++) {
			int x=read();
			t[i].push_back(x);
		}
		for(int j=0;j<slen;j++)
		for(int g=0;g<slen;g++) {
			if(g!=j)
				s[t[i][j]].push_back(t[i][g]);
		}
	}
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),cmp2);
		s[i].erase(unique(s[i].begin(),s[i].end()),s[i].end());
	}
	sort(a+1,a+1+n,cmp);
	int ans=0;
	memset(vis,0,sizeof vis);
	for(int i=1;i<=n;i++) {
		int id=a[i].id;
		for(int j=0;j<s[id].size();j++) {
			if(i==1&&j==0)  {
				vis[id]=s[id][j];
				ans+=v[id]*v[s[id][j]];
			}
			if(vis[id]==s[id][j]) continue;
 			if(!vis[s[id][j]]) {
				vis[s[id][j]]=id;
				ans+=v[s[id][j]]*v[id]; //0?!!!!
			}
		}
	}
	cout<<ans<<endl;
	return 0;
}
//4357810612
//2116940871
//38711
//43027
