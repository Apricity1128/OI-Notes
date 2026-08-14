#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("roadblock.in","r",stdin);
	freopen("roadblock.out","w",stdout);
}
int n,k;
const int N=1e5+100;
int a[N],d[N],h[N];
int work1(){
	int cnt=0,tag1=0,tag2=0;
	for(int i=1;i<=n+1;i++) {
		if(a[i]>k) {
			int c=min(a[i]-k,tag2);
			a[i]-=c;
			tag2-=c;
			if(a[i]<=k) continue; 
			int t=a[i]-k;
			cnt+=t;
			tag1+=t; // 后面加 
//			for(int j=i+1;j<=n+1;j++) {
//				if(a[j]<-k) {
//					int x=min(t,-k-a[j]);
//					a[j]+=x;
//					t-=x;
//					if(t==0) break;
//				} 
//			}
		}
		if(a[i]<-k) {
			int c=min(-k-a[i],tag1);
			a[i]+=c;
			tag1-=c;
			if(a[i]>=-k) continue;
			int t=-k-a[i];
			cnt+=t;
			tag2+=t; // 后面减 
//			for(int j=i+1;j<=n+1;j++) {
//				if(a[j]>k) {
//					int x=min(t,a[j]-k);
//					a[j]-=x;
//					t-=x;
//					if(t==0) break;
//				}
//			}
		}
	}
	return cnt;
}
int b[N],c[N];
int work2() {
	int cnt=0,tag=0;
	for(int i=1;i<=n;i++) {
		if(c[i]<b[i]) {
			tag+=(b[i]-c[i]);
			cnt+=(b[i]-c[i]);
		}
		if(c[i]>b[i]) {
			int x=min(tag,c[i]-b[i]);
			tag-=x;
			c[i]-=x;
		}
	}
	return cnt;
} 
signed main(){
	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		d[i]=read();
		a[i]=d[i]-d[i-1];
	}
	a[n+1]=0-d[n];
	for(int i=1;i<=n;i++) {
		h[i]=read();
		b[i]=h[i]-h[i-1];
	}
	b[n+1]=0-b[n];
	int ans=work1()+work2();
	cout<<ans<<endl;
	return 0;
}
