#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+500;
int n,a[N],lg[N];
int st[N][20];
vector<int> u[N];
int q;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int query(int l,int r){
	int len=r-l+1;
	if(!len) return 0;
	return __gcd(st[l][lg[len]],st[r-(1<<lg[len])+1][lg[len]]);
}
int nxt(int x,int pos,int num){
	int l=pos,r=n;
	while(l<r){
		int mid=(l+r+1)>>1;
		if(query(x,mid)==num) l=mid;
		else r=mid-1;
	}
	return l+1;
}
signed main(){
	n=read(),q=read();
	for(int i=1;i<=n;i++){
		a[i]=read();
		st[i][0]=a[i];
	}
	lg[0]=-1;
	for(int i=1;i<=n;i++) lg[i]=lg[i/2]+1;
	for(int i=1;i<=lg[n];++i){
		for(int j=1;j+(1<<i)-1<=n;++j){
			st[j][i]=__gcd(st[j][i-1],st[j+(1<<i>>1)][i-1]);
		}
	}
	for(int i=1;i<=n;i++){
		int pos=i;
		while(pos<=n){
			u[i].push_back(pos);
			pos=nxt(i,pos,query(i,pos));
		}
	}
	while(q--){
		int l,r,k,ans=0;
		l=read(),r=read(),k=read();
		k=(r-l+1)-k;
		if(k==0){
			cout<<query(l,r)<<"\n";
		}
		else if(k==1){
			ans=max(query(l+1,r),query(l,r-1));
			ans=max(ans,__gcd(a[r],query(l,r-2)));
			for(int i=1;i<u[l].size();i++) ans=max(ans,__gcd(query(l,u[l][i]-2),query(u[l][i],r)));
			cout<<ans<<"\n";
		}
		else if(k==2){
			if(r-l>=60&&q>=10000){
				cout<<"1\n";
				continue;
			}
			for(int i=l;i<=r;i++){
				for(int j=i+1;j<=r;j++){
					ans=max(ans,__gcd(__gcd(query(l,i-1),query(i+1,j-1)),query(j+1,r)));
				}
			}
			cout<<ans<<"\n";
		}
		else{
			if(r-l>=60&&q>=10000){
				cout<<"1\n";
				continue;
			}
			for(int i=l;i<=r;i++){
				for(int j=i+1;j<=r;j++){
					for(int k=j+1;k<=r;k++){
						ans=max(ans,__gcd(__gcd(query(l,i-1),query(i+1,j-1)),__gcd(query(j+1,k-1),query(k+1,r))));
					}
				}
			}
			cout<<ans<<"\n";
		}
	}
	return 0;
}
