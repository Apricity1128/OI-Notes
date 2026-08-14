#include<iostream>
#include<algorithm>
#include<iomanip>
#include<cstring>
#include<cstdio>
#include<cmath>
#include<vector>
using namespace std;
const int N=1e5+5;
const int mod=1e9+7;
struct node {
	long long day,num;
} q[N];
long long n,ans,top,a[N];
long long check(long long x) {
	long long l=1,r=top,mid;
	if(top==0) return -1;
	while(l<r) {
		mid=(l+r)/2;
		if(q[mid].day >x) r=mid-1;
		else if(q[mid].day <x) l=mid;
		else return mid;
	}
	return -1;
}
bool cmp(node hh,node mm) {
	return hh.day <mm.day ;
}
int main() {
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	scanf("%d",&n);
	for(int i=1; i<=n; i++) {
		long long x,y;
		scanf("%lld%lld",&x,&y);
		long long k=check(x);
		if(k==-1) q[++top]= {x,y};
		else q[k]= {x,y};
		sort(q+1,q+top+1,cmp);
		long long pre=0;
		ans=0;
		for(int i=1; i<top; i++)
			if(pre+q[i].day +q[i].num-1 >=q[i+1].day ) {
				ans=ans+((q[i+1].day-1)+q[i].day)%mod*(q[i+1].day-q[i].day)/2%mod;
				pre=pre+q[i].day+q[i].num-q[i+1].day;
				ans=ans%mod;
			} else {
				ans=ans+(q[i].day+q[i].day+pre+q[i].num-1)%mod*(pre+q[i].num )/2%mod;
				pre=0;
				ans=ans%mod;
			}
		ans=ans+(q[top].day +q[top].day +pre+q[top].num-1)%mod*(pre+q[top].num )/2%mod;
		ans=ans%mod;
		printf("%lld\n",ans);
	}
	return 0;
}
