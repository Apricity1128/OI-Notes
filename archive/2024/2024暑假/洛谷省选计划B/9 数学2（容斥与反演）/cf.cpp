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
pii a[1000];
void work() {
	int n=read(),x=read();
	for(int i=1;i<=n;i++) a[i]=pii(read(),i);
	sort(a+1,a+1+n);
	int sum=0;
	for(int i=1;i<=n;i++) {
		sum+=a[i].fi;
		if(sum==x) {
			if(a[n].fi!=a[i].fi) {
				swap(a[n],a[i]);puts("YES");
				for(int j=1;j<=n;j++) {
					cout<<a[j].fi<<" ";
				}
				cout<<"\n";return ;
			}
		}
	}
	if(sum==x) puts("NO");
	else {
		puts("YES");
		for(int i=1;i<=n;i++) cout<<a[i].fi<<" ";cout<<endl;
	}
}
int main(){
//	fil();
int T=read();while(T--) work();return 0;
}

