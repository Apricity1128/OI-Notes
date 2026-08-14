#include<iostream>
#include<cstdio>
#include<queue>
#include<map>
using namespace std;
long long n,q,ans=0,cnt=0;
struct stu{
	int a1,a2;
}a[5005]; 
map <long long,long long  > nm;
long long getsum(long long x,long long y){
	return (2*x+y-1)*y/2;
}
void calc(long long x,long long y){
	if(nm[x]==0){
		nm[x]=++cnt;
	}
	if(cnt==1){
		ans=getsum(x,y);
		return ;
	}
	a[nm[x]].a1=x,a[nm[x]].a2=y;
	long long tans=0,tmp=0;
	for(int i=1;i<cnt;i++){
		if(a[i+1].a1-a[i].a1>a[i].a2+tmp){
			tans+=getsum(a[i].a1,a[i].a2+tmp);
			tmp=0;
		}
		else{
			tmp=((a[i].a2+tmp)-(a[i+1].a1-a[i].a1));
			tans+=getsum(a[i].a1,a[i+1].a1-1);
		}
	}
	ans=tans;
	return ;
} 
int main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	scanf("%lld",&q);
	while(q--){
		long long x,y;
		scanf("%lld%lld",&x,&y);
		calc(x,y);
		printf("%lld\n",ans);
	} 
	fclose(stdin);
	fclose(stdout);
	return 0;
}
 
