#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef long long ll;
const int N=110;
int n,m,h[N];
int up(int u,int d){return u/d+(u%d?1:0);} 
int rhs=0;
bool vaild(int k){
	int lhs=0;
	for(int i=1;i<=n;i++){
		lhs+=up(h[i],k);
	}
	return lhs*k<rhs;
}
const int T=1e7+10;
int v[T],tot;
void d(int x){
	for(int i=1;i*i<=x;i++){
		if(x%i==0){
			v[++tot]=i;
			v[++tot]=x/i;
		}
	}
}
void bf(){
	int mx=0;
	for(int i=1;i<=n;i++)mx=max(mx,h[i]),rhs+=h[i],d(h[i]);
	rhs+=m;
	int sum=0;
	for(int i=1;i<=n;i++)sum+=mx-h[i];
	sum=m-sum;
	if(sum>=n){
		cout<<sum/n+mx<<endl;
		return;
	}
	d(rhs);
	sort(v+1,v+1+tot);
	tot=unique(v+1,v+1+tot)-v-1;
	reverse(v+1,v+1+tot);
	int l=0,r=0;
	for(int i=1;i<tot;i++){
		if(!vaild(v[i])&&vaild(v[i+1])){
			l=v[i+1],r=v[i];
			break;
		}
	}
	while(l<r){
		int mid=(l+r+1)>>1;
		if(vaild(mid))l=mid;
		else r=mid-1;
	}
	cout<<l<<endl;
}
signed main(){
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>h[i];
	bf();
	return 0;
}
