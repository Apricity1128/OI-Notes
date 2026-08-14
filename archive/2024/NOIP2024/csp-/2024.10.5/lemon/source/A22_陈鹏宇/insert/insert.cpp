#include<iostream>
#include<cstdio>
#include<queue>
using namespace std;
const long long N=5e6+5;
deque< pair<long long ,long long > > nm;
long long n,m,s,a[N],ans=0,tans=0;;
long long read1(){
	long long ina=0;
	bool flag=0;
	char c=getchar();
	if(c=='-'){
		flag=1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		ina*=10;
		ina+=(c-'0');
		c=getchar();
	} 
	if(flag){
		ina=ina*(-1);
	}
	return ina;
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	n=read1(),m=read1(),s=read1();
	for(int i=1;i<=n;i++){
		a[i]=read1();
	}
	for(int i=1;i<=1;i++){
		nm.push_back(make_pair(a[i],i));
	}
	for(int i=2;i<=n;i++){
	while(nm.size()&&i-nm.front().second>m-1){
			nm.pop_front()	;
		}
		if(i>=m){
		//printf("%lld ",max(nm.front().first,a[i]));
		ans+=max(nm.front().first,a[i]);
		}
		while(nm.size()&&a[i]>nm.back().first){
			nm.pop_back();
		}
		nm.push_back(make_pair(a[i],i));
	}
	long long lmax=s,rmax=s;
	for(int i=1;i<=m-1;i++){
		lmax=max(lmax,a[i]);
	}
	for(int i=n;i>=n-m+2;i--){
		rmax=max(rmax,a[i]);
	}
	printf("%lld",ans+max(lmax,rmax));
	fclose(stdin);
	fclose(stdout);
	return 0;
}
 
