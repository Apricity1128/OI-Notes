#include <bits/stdc++.h>
using namespace std;
const int N=1e5+100;
void fil(){
	freopen("ksteps.in","r",stdin);
	freopen("ksteps.out","w",stdout);
}
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
//const int N=1e5+100;
int a[N],f[N],cnt[N];
vector<int>s[N];
int main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++) {
		cnt[a[i]]++;
	}
	int tot=unique(a+1,a+1+n)-(a+1);
	for(int i=1;i<=a[tot];i++){
		for(int j=1;j*j<=i;j++) {
			if(i%j==0) {
				s[i].push_back(j);
				if(j*j!=i) s[i].push_back(i/j);
			}
		}
	}
	int ans=0;
	f[1]=0;
	for(int i=1;i<=a[tot];i++) {
		for(int j=0;j<s[i].size();j++){
			int x=s[i][j];
			f[i]=max(f[i],f[x]);
		}
		f[i]+=cnt[i];
		if(cnt[i]) ans=max(ans,f[i]);
	}
	cout<<ans;
	return 0;
}
