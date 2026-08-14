#include<cstdio>
#include<iostream>
#include<cmath>
#include<algorithm>
#define ll long long
using namespace std;
const int N=3e5+100;
struct Q{
	int l,r,id;
}q[N];
int n,m,sn,ansi=0x3f3f3f3f;
int a[N],temp[N],s[N];
int blk(int x){
	return (x-1)/sn+1;
}
bool cmp(Q a,Q b){
	return blk(a.l)==blk(b.l)?((blk(a.l)&1) ? a.r<b.r : a.r>b.r) : a.l<b.l;
}
int work(int x){
	for(int i=x;i>=1;i--)
	if(temp[i]){
		ansi=min(ansi,abs(i-x));
		break;
	}
	for(int i=x;i<=300;i++)
	if(temp[i]){
		ansi=min(ansi,abs(i-x));
		break;
	}
}
int work1(int x){
		for(int i=1; i<=300; i++)
				for(int j=i+1; j<=300; j++)
					if(temp[i]&&temp[j]) ansi=min(ansi,abs(i-j));
}
int main() {
	cin>>n;
	for(int i=1; i<=n; i++){
		cin>>a[i];
	}
	cin>>m;
	if(m<=1000&&n<=1000) {
		for(int i=1; i<=m; i++) {
			int l,r;
			int ans=1e9+1000;
			cin>>l>>r;
			for(int i=l; i<=r; i++)
				for(int j=i+1; j<=r; j++)
					ans=min(ans,abs(a[i]-a[j]));
			cout<<ans<<endl;
		}
		return 0;
	}
	else{
		sn=n/sqrt(n);
		for(int i=1;i<=m;i++){
		cin>>q[i].l>>q[i].r;
		q[i].id=i;
		}
		sort(q+1,q+1+m,cmp);
		int l=1,r=0;
		for(int i=1;i<=m;i++){
			while(l>q[i].l){
				temp[a[--l]]++;
				work(a[l]);
			}
			while(r<q[i].r){
				temp[a[++r]]++;
				work(a[r]);
			}
			while(l<q[i].l){
				temp[a[l++]]--;
				work1(a[l]);
			}
			while(r>q[i].r){
				temp[a[r--]]--;
				work1(a[r]);
			}
			s[q[i].id]=ansi;
		}
		for(int i=1;i<=m;i++)
		cout<<s[i]<<endl;
	}
	return 0;
}
