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
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n,k;
const int N=5e5+50;
int a[N],w[N];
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
int main(){
//	fil();
	n=read(),k=read();
	int ans=0;
	vector<int>b,c;
	for(int i=1;i<=n;i++) a[i]=read(),w[a[i]]=1;
	for(int i=1;i<=n;i++) {
		if(w[i]==0) b.push_back(i),c.push_back(i);
	}
	do{
		for(int i=1;i<=n;i++) {
			t.t[i]=0;
		}
		for(int i=0;i<b.size();i++) {
			a[c[i]]=b[i];
		}
		int sum=0;
		for(int i=1;i<=n;i++) {
			sum+=t.query(1,a[i]);
			t.add(a[i],1);
		}
		if(sum==k) ans++; 
	}while(next_permutation(b.begin(),b.end()));
	cout<<ans<<endl;
	return 0;
}

