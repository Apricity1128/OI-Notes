#include<cstdio>
#include<iostream>
using namespace std;
int n,q;
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%d%d",&n,&q);
	while(q--){
		int op=0;
		scanf("%d",&op);
		if(op==0){
			int l,r,x;
			scanf("%d%d%d",&l,&r,&x);
		}
		else{
			int k;
			scanf("%d",&k);
			printf("?\n");
		}
	}
	return 0;
}
