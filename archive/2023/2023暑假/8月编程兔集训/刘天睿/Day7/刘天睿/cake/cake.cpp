#include <bits/stdc++.h>
using namespace std;
void fil(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
}
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int m,n;
const int N=1e5+50;
int vis[N],l[N],s[N],cf[N];
int main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) l[i]=read();
	for(int i=1;i<=m;i++) s[i]=read(),vis[s[i]]++;
	int sum=0,ans=0;
	for(int i=1;i<=n;i++) {
		sum+=cf[i];
		if(sum<l[i]) {
			for(int j=i;j>=i-8;j--) {
				while(vis[j]) {
					vis[j]--;
					sum++;ans++;
					cf[j+9]--;
					if(sum>=l[i]) break;
				}
				if(sum>=l[i]) break;
			}
			
		}
	}
	cout<<ans;
	return 0;
}
