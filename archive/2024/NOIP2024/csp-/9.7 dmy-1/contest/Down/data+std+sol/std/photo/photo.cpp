#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define str string
string s;
void fil(){
//	freopen(((str)("1-")+s+(str)(".in")).c_str(),"r",stdin);
//	freopen(((str)("1-")+s+(str)(".ans")).c_str(),"w",stdout);
	freopen("photo.in","r",stdin);
	freopen("photo.out","w",stdout);
}
/*
20:n\le 2000
30 (n,k)=1
20 m\le 500
30 k,m\le n,1\le n\le 2\times 10^5
*/ 
const int N=6e5+500;
int a[N],cnt[N],gap[N];
vector<pii>ask;
int n,m,k;
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void add(int x,int k) {
		while(x<2*n) t[x]+=k,x+=lowbit(x);
		return ;
 	}
 	int qry(int x) {
 		int ans=0;
 		while(x) ans+=t[x],x-=lowbit(x);
 		return ans;
	}
	int query(int l,int r){
		if(r<l) {
			return 0;
		}
		return qry(r)-qry(l-1);
	}
}t;
int ct[N],ans[N];
void work() {
	fil();
	n=read(),m=read(),k=read();
	memset(a,0,sizeof a);
	memset(cnt,0,sizeof cnt);
	memset(ct,0,sizeof ct);
	memset(ans,0,sizeof ans);
	memset(gap,0,sizeof gap);
	memset(t.t,0,sizeof t.t);
	ask.clear();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		ct[a[i]]++;
	}
	int st=0,sum=0;
	for(int i=n+1;i<2*n;i++) {
		a[i]=a[i-n];
	}
	vector<pii>vec;
	while(1) {
		sum++;
		ask.push_back(pii(st+1,st+k));
		st=(st+k)%n;
		if(st==0) break;
	}
	sort(ask.begin(),ask.end());
	int j=0;
	for(int i=1;i<2*n;i++) {
		if(gap[a[i]]){
			cnt[a[i]]+=t.query(gap[a[i]]+1,i);
		}else{
			cnt[a[i]]+=t.query(1,i);
		}
		gap[a[i]]=i;
		while(j<ask.size()&&ask[j].se<=i) {
			t.add(ask[j].fi,1);
			j++;
		}
	}
	for(int i=1;i<=m;i++) {
		if(ct[i]>=1) {
			cout<<(sum-cnt[i])<<" ";
		}else if(ct[i]==0) {
			cout<<0<<" ";
		}
	}
	return ;
}

int main(){
	fil();
	work();
	return 0;
}

