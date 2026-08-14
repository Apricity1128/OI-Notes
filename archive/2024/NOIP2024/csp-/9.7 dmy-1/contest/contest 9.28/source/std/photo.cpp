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
	freopen("ex_photo4.in","r",stdin);
	freopen("photo.out","w",stdout);
}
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
int main(){
//	fil();
	n=read(),m=read(),k=read();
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
//		vector<int>tmp(3000);
//		for(int j=st+1;j<=st+k;j++) {
//			if(!tmp[a[j]]) {
//				ans[a[j]]++;
//				tmp[a[j]]=1;
//			}
//		}
//		if(tmp[1]==0) {
//			vec.push_back(ask.back());
////			cout<<st+1<<" "<<st+k<<endl;
//		}
		st=(st+k)%n;
		if(st==0) break;
	}
	sort(ask.begin(),ask.end());
	int j=0;
	for(int i=1;i<2*n;i++) {
		if(gap[a[i]]){
//			if(a[i]==1) {
////				cout<<"ai=1: "<<t.query(gap[a[i]]+1,i)<<endl;
////				cout<<gap[a[i]]+1<<" "<<i<<endl;
//			}
			cnt[a[i]]+=t.query(gap[a[i]]+1,i);
		}else{
			cnt[a[i]]+=t.query(1,i);
		}
		gap[a[i]]=i;
		while(j<ask.size()&&ask[j].se<=i) {
			t.add(ask[j].fi,1);
			j++;
//			cout<<"upd:"<<ask[j].fi<<endl; 
		}
	}
// 	for(int i=1;i<=m;i++) {
// 		cout<<ans[i]<<" ";
//	}
	for(int i=1;i<=m;i++) {
		if(ct[i]>=1) {
			cout<<(sum-cnt[i])<<" ";
		}else if(ct[i]==0) {
			cout<<0<<" ";
		}
	}
	return 0;
}

