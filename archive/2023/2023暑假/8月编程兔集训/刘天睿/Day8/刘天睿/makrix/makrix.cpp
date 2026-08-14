#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define int long long
int n,m;
const int N=3000+100;
int b[N][N],c[N][N],f[N][N],a[N][N];
signed main(){
	freopen("makrix.in","r",stdin);
	freopen("makrix.out","w",stdout);
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			b[i][j]=read();
		}
	} 
	for(int i=1;i<=n;i++) {
		for(int j=2;j<=m;j++) {
			a[i][j]=b[i][j]-b[i][j-1];
		}
	}
	stack<int>s;
	for(int j=2;j<=m;j++) {
		for(int i=1;i<=n;i++) {		
			if(a[i][j]<=a[i-1][j]) {	
				s.push(i);
			}else{
				int cnt=0;
				while(!s.empty()) {
					int t=s.top();s.pop();
					f[t][j]=++cnt;
				}
				s.push(i);
			}
		}
		int cnt=0;
		while(!s.empty()) {
			int t=s.top();s.pop();
			f[t][j]=++cnt;
		}
	}
	int anss=0;
	for(int i=1;i<=n;i++) {
        int ans=0;
        stack<int>s;s.push(0);f[i][++m]=0;
        for(int j=1;j<=m;j++)
        {
            while(f[i][j]<f[i][s.top()])
            {
                long long a=f[i][s.top()];s.pop();
                long long b=j-s.top();
                if(a*b>ans)ans=a*b;
            }
            s.push(j);
        }
        anss=max(anss,ans);
	}
	cout<<anss;
	return 0;
}
