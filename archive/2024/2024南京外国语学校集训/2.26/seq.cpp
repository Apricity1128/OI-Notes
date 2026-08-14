#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("seq.in","r",stdin);
	freopen("seq.out","w",stdout);
}
const int N=3e5+50;
int a[N],sum[N],tag[N];
int n;
bool check(int mid,int l,int r) {
	int x;
	for(int i=l+2;i<=r;i++) {
		if(abs(sum[i]-sum[i-1])>mid) return 0;
	}
	int t=sum[r+1];sum[r+1]=sum[l];
	for(int i=l+1;i<=r+1;) {
		int j=i;
		for(j=i;j<=r+1;j++) {
			if(sum[j]>sum[i]+mid) {
				j--;break;
			}
		}
		tag[j]=1;
		i=j;
	}
	int ans=0,las=sum[r+1];
	for(int i=r;i>=l+1;i--) {
		if(!tag[i]) ans=max(ans,las-sum[i]);
		las=sum[i];
	}
	sum[r+1]=t;
	if(ans<=mid) return 1;
	return 0;
}
bool check2(int mid,int l,int r) {
	//l:pos2,r:n
	int x;
	for(int i=l;i<=r-1;i++) if(sum[i]-sum[i-1]>mid) return 0;
	for(int i=l-1;i<=r-1;i++) {
		int j;
		for(j=l-1;j<=r-1;j++) {
			if(sum[j]>sum[i]+mid) {
				j--;break;
			} 
		}
		tag[j]=1;
		i=j;
	}
	int ans=0,las=sum[r-1];
	for(int i=r-1;i>=l;i--) {
		if(!tag[i]) {
			ans=max(ans,las-sum[i]);
			las=sum[i];
		}
	}
	if(ans<=mid) return 1;
	return 0;
}
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=sum[i]=0;
	for(int i=1;i<=n;i++) a[i]=read(),sum[i]=sum[i-1]+a[i];
	sort(sum+1,sum+n);
	if(sum[n]<sum[0]) swap(sum[n],sum[0]);
	int pos1=lower_bound(sum+1,sum+n,sum[0])-sum-1; //last < sum[0]
	int pos2=upper_bound(sum+1,sum+n,sum[n])-sum; //first > sum[n]
	cout<<pos1<<" "<<pos2<<endl;
	int l=0,r=1e9,mid=0,ans=0;
	queue<int>q1,q2;
	for(int i=pos1;i>=1;i--) {
		if(i%2==pos1%2) q1.push(i);
		else q2.push(i);
	}
	int las=0;
	while(!q1.empty()) ans=max(ans,abs(sum[q1.front()]-sum[las])),printf("%d %d %d\n",q1.front(),las,sum[q1.front()]-sum[las]),las=q1.front(),q1.pop();
	while(!q2.empty()) ans=max(ans,abs(sum[q2.front()]-sum[las])),printf("%d %d %d\n",q2.front(),las,sum[q2.front()]-sum[las]),las=q2.front(),q2.pop();
	cout<<pos1<<" "<<ans<<endl;
	for(int i=pos1+1;i<pos2;i++) ans=max(ans,abs(sum[i]-sum[i-1]));
	for(int i=n-1;i>=pos2;i--) {
		if(i%2!=(n-1)%2) q1.push(i);
		else q2.push(i);
	}
	las=pos2-1;
	while(!q1.empty()) ans=max(ans,abs(sum[q1.front()]-sum[las])),las=q1.front(),q1.pop();
	while(!q2.empty()) ans=max(ans,abs(sum[q2.front()]-sum[las])),las=q2.front(),q2.pop();
	cout<<ans<<endl;
}
signed main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}
/*
1
4
2 3 4 -8
0 2 5 9 1
0 2 5 9 1
0 2 9 5 1

*/
