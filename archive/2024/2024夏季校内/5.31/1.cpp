#include <bits/stdc++.h>
#define ll long long
#define db if(0)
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
int n;
const int N=1e5+5;
int a[N],sum[40],b[N];
int calc(int st) {
	priority_queue<pii>q;
	for(int i=st;i<=n;i+=2) {
		q.push(pii(-a[i],i));
	}
	int m=n;
	while(!q.empty()) {
		int x=q.top().se;q.pop();
		b[x]=m;
		m--;
	}
	if(st==3) {
		q.push(pii(-1e9,1));
	}
	for(int i=st-1;i<=n;i+=2) {
		int x=min(a[i-1]+b[i-1],a[i+1]+b[i+1])-a[i];
		if(i==1) x=a[i+1]+b[i+1]-a[i];
		if(i==n) x=a[i-1]+b[i-1]-a[i];
		q.push(pii(-x,i));
	}
	m=1;
	while(!q.empty()) {
		int x=q.top().se;q.pop();
		b[x]=m;m++;
	}
	int sum=0;
	for(int i=2;i<n;i++) {
		if(a[i]+b[i]>a[i-1]+b[i-1]&&a[i]+b[i]>a[i+1]+b[i+1]) {
			sum++;
		}
	}
	return sum;
}
 
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int p=calc(2);
	int q=calc(3);
	if(p<=q) {
		for(int i=1;i<=n;i++) {
			printf("%d ",b[i]);
		}
	}else{
		calc(2);
		for(int i=1;i<=n;i++) {
			printf("%d ",b[i]);
		}
	}
	printf("\n");
}
int main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}
