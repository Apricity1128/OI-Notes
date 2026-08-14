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
const int N=5e5+500;
int a[N],mx[N],ans[N],pre[N];
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read(),mx[i]=max(mx[i-1],a[i]);
	for(int i=n;i>=1;i--) {
		ans[i]=ans[i+1]+(mx[i]>mx[i-1]);
	}
	for(int i=1;i<=n;i++) {
		pre[i]=pre[i-1]+(mx[i]>mx[i-1]);
	}
	int res=pre[n];
	for(int i=1;i<=n;i++) {
		if(mx[i]>mx[i-1]) {
			int t=mx[i-1],sum=0,j;
			for(j=i+1;j<=n;j++) {
				if(a[j]>mx[i]) {
					break;
				}
				if(a[j]>t) sum++,t=a[j];
			}
			res=max(res,pre[i-1]+sum+ans[j]);
		}
	}
	cout<<res<<endl;
	return 0;
}

