#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<cmath>
#include<algorithm>
#include<vector>
using namespace std;
int o,n,m,k,t;
const int mod=1e9+7;
int main() {
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	scanf("%d",&o);
	while(o--) {
		scanf("%d%d%d%d",&n,&m,&k,&t);
		if(t==0) {
			if(n*m<=k)
				printf("0\n");
			else if(k==2) {
				long long num1=n*m%mod,num2;
				num2=num1;
				num1=num1*(num1-1)/2%mod;
				num2=(2*num2-n-m+mod+mod)%mod;
				num1=num1+mod-num2;
				num1=num1%mod;
				printf("%d\n",num1);
			} else {
				long long num1=n*m%mod,num2;
				num2=num1;
				num1=num1*(num1-1)%mod*(num1-2)/6%mod;
				num2=(2*num2-n-m+mod+mod)%mod*(n*m-2)%mod;
				num2=num2+mod+mod-2*(n*(m-1)-m)-4*(n-1)*(m-1)%mod;
				num2=num2%mod;
				num1=num1-num2+mod;
				num1=num1%mod;
				printf("%d\n",num1);
			}
		}
	}
	return 0;
}
