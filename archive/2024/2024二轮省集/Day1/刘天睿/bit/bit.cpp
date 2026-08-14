#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("bit.in","r",stdin);
	freopen("bit.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=15;
int a[N],b[N],c[N],sum[N],f[N][N];
map<int,int>mp;
signed main() {
	fil();
	int n=read(),m=read();
	for(int i=0;i<=n;i++) {
		a[i]=read();b[i]=i,c[i]=i;
	}
	vector<int>p;
	for(int i=1;i<n;i++) p.push_back(i);
	do{
		for(int i=1;i<=n;i++) b[i]=c[i];
		for(int x:p) {
			int id=0;
			for(int i=1;i<=n;i++) id=id*11+b[i];
			if(mp[id]==1) {
				
			}else{
				mp[id]=1;
				memset(sum,0,sizeof sum);
				for(int i=1;i<=n;i++) {
					sum[abs(i-b[i])]++;
				}
				for(int i=1;i<n;i++) {
					f[i][sum[i]]++;
				}
			}
			swap(b[x],b[x+1]);
		}
		int id=0;
		for(int i=1;i<=n;i++) id=id*11+b[i];
			if(mp[id]==1) {
				
			}else{
				mp[id]=1;
				memset(sum,0,sizeof sum);
				for(int i=1;i<=n;i++) {
					sum[abs(i-b[i])]++;
				}
				for(int i=1;i<n;i++) {
					f[i][sum[i]]++;
				}
			}
	}while(next_permutation(p.begin(),p.end()));
	int sum=0;
	for(int i=1;i<n;i++) {
		int sum=0;
		for(int j=0;j<=n;j++) {
			sum=(sum+a[j]*f[i][j]%m)%m;
		}
		cout<<sum<<endl;
	}
	return 0;
}

