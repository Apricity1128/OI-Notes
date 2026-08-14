#include <bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag; 
} 
void fil() {
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
}
const int N=2e6+500; 
int ans[N],a[N];
deque<int>q1,q2;
int main() {
	fil();
	int n=read(),res=0;
	for(int i=1;i<=n;i++) a[i]=read();
//	for(int i=1;i<=n;i++) ans[i]=a[i]-1;
////	q1.push(1);q2.push(1);
//	for(int i=1;i<=n;i++) {
//		while(!q1.empty()&&a[i]>=a[q1.back()]) {
//			ans[q1.back()]-=a[q1.back()];ans[q1.back()]+=a[i];
//			q1.pop_back();
//		}
//		q1.push_back(i);
//		while(!q2.empty()&&a[i]<=a[q2.back()]) {
//			ans[q2.back()]+=a[q2.back()];ans[q2.back()]-=a[i];
//			q2.pop_back();
//		}
//		q2.push_back(i);
//		for(int j=1;j<=i;j++) {
//			cout<<ans[j]<<" ";
//			res=max(res,ans[j]-i);
//		}
//		cout<<endl;
//	}
//	cout<<res<<endl;
	for(int i=1;i<=n;i++) {
		int mx=a[i],mn=a[i];
		for(int j=i+1;j<=n;j++) {
			mx=max(mx,a[j]);mn=min(mn,a[j]);
			res=max(res,mx-mn-j+i-1);
		}
	}
	cout<<res<<endl;
	return 0; 
} 
