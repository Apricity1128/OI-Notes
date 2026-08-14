#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdlib>
#include<cstdio>
#define LL long long
using namespace std;
const int N=1e6+2;
int n;LL x,ans,cnt[1040];
template<typename T>inline void in(T &x){
    int f=0;x=0;char c=getchar();
    while(c<'0'||c>'9')f|=c=='-',c=getchar();
    while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
    x=f?-x:x;
}
inline int judge(Re i,Re j){
	for(LL k=1;k<=10;++k)if(((i>>k-1)&1)&&(j>>k-1)&1)return 1;
	return 0;
}
int main(){
	freopen("training.in","r",stdin);
	freopen("training.out","w",stdout);
	in(n);
	for(Re i=1;i<=n;++i){
		in(x);Re tmp=0;
		if(!x)tmp|=1;
		while(x)tmp|=1<<(x%10),x/=10;
		++cnt[tmp];
	}
	for(LL i=1;i<=1024;++i)
		for(LL j=i+1;j<=1024;++j)
			if(judge(i,j))ans+=cnt[i]*cnt[j];
	for(LL i=1;i<=1024;++i)ans+=cnt[i]*(cnt[i]-1)/2;
	printf("%lld",ans);
	return 0;
}
