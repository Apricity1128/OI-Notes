#include<iostream>
#include<cstdio>
#include<set>
#include<vector>
#include<algorithm>
using namespace std;
const long long N=5e5+5;
long long n,q,a[N];
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%lld%lld",&n,&q);
	for(int k=1;k<=q;k++){
		long long tmpt,l,r,x;
		scanf("%lld",&tmpt);
		if(tmpt==1){
			scanf("%lld",&x);
			if(a[x]==-1){
				printf("0\n");
			}
			if(a[x]==1){
				printf("1\n");
			}
			if(a[x]==0){
				printf("?\n");
			}
		}
		else{
			scanf("%lld%lld%lld",&l,&r,&x);
			if(x==0){
				for(int i=l;i<=r;i++){
					a[i]=-1;
				}
			}
			else{
				long long  flag=0,tmp1=0;
				for(int i=l;i<=r;i++){
					if(a[i]==0){
						flag++;
						tmp1=i;
					}
				}
				if(flag==1){
					a[tmp1]=1;
				}
			}
				}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
