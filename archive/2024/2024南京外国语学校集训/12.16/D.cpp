#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	int x;
	scanf("%lld",&x);
	return x;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=5e5+500;
struct S{
	int a,b,c;
}s[N];
bool cmp(S a,S b) {
	return a.c>b.c;
}
signed main(){
	//fil();
	
	int n=read(),a0=0;
	for(int i=1;i<=n;i++) {
		s[i].a=read();
	} 
	for(int i=1;i<=n;i++) s[i].b=read();
	for(int i=1;i<=n;i++) s[i].c=read();
	int is0=0;
	for(int i=1;i<=n;i++) {
		if(s[i].a!=0) {
			is0=max(is0,min(s[i].a+s[i].c,s[i].b));
		}
	}
	if(is0==0) {
		int ans=0;
		for(int i=1;i<=n;i++) {
			printf("%lld ",s[i].a+(s[i].a!=0)*s[i].c);
			ans+=s[i].a+(s[i].a!=0)*s[i].c;
		}
		cout<<endl;
		cout<<ans;
		return 0;
	}
	for(int i=1;i<=n;i++) {
		if(s[i].a!=0) {
			s[i].a+=s[i].c;s[i].c=0;
		}else{
			if(s[i].b!=0) {
				s[i].a+=s[i].c;s[i].c=0;
			}
		}
	}
	int sum=0,sum2=0;
	for(int i=1;i<=n;i++) {
		if(s[i].a!=0) sum+=min(s[i].a,s[i].b);
		if(s[i].a!=0) sum2+=s[i].a;
	}
	for(int i=1;i<=n;i++) {
		if(s[i].a==0) {
			printf("%lld ",sum+(sum!=0)*s[i].c);
		}else{
			printf("%lld ",sum-min(s[i].a,s[i].b)+s[i].a);
		}
	}
	printf("\n");
	sort(s+1,s+1+n,cmp);
	int tot=sum;
	for(int i=1;i<=n;i++) {
		if(s[i].a==0) {
			if(tot) sum2+=s[i].c,tot=tot-1;
		}
	}	
	printf("%lld",sum2);
//	cout<<sum2<<endl;
	return 0;
}

