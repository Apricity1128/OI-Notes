#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int a=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	while('0'<=ch&&ch<='9')a=a*10+ch-48,ch=getchar();
	return a; 
}int a[500005],n,k,mx,mn;
bool ok(int x){
	int cnt=0,mx=0;
	for(int i=1; i<=n; i++){
		cnt+=(a[i]>=x);
		if(cnt>=(i+67)/2){
			mx=max(mx,i);
		}
	}
//	cout<<cnt<<" "<<(((cnt*1ll)<<k)>=n)<<endl;
	return (((mx*1ll)<<k)>=n);
}
int main(){
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout);
	int T=read();
	while(T--){
		n=read(),k=read(),mx=0,mn=2000000000;
		for(int i=1; i<=n; i++)scanf("%d",&a[i]),mx=max(mx,a[i]),mn=min(mn,a[i]);
		if(k>=50){
			printf("%d\n",mx);
		}else{
			int l=mn,r=mx;
			while(r-l>1){
				int mid=l+r>>1;
				if(ok(mid))l=mid;
				else r=mid-1;
			}
//			cout<<l<<" "<<r<<endl;
			if(ok(r))printf("%d\n",r);
			else printf("%d\n",l);
		}
	}
	return 0;
}
