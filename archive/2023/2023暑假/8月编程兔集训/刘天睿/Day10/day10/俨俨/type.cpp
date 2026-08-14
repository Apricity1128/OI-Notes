#include<iostream>
#include<cstdio>
#include<cmath>
#include<cstring>
#include<algorithm>
using namespace std;
char S[20005],T[2005];
int ls,lt,bj,ans=0;
int main(){
	scanf("%s%s",S+1,T+1);
	ls=strlen(S+1);
	lt=strlen(T+1);
	for(int i=1;i<=ls;ans++,i++){
		bj=1;
		for(int j=1;j<=lt;j++)
			if(S[i+j-1]!=T[j]){bj=0;break;}
		if(bj)	i+=lt-1;
	}
	printf("%d",ans);
}
