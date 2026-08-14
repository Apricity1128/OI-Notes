#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
int n,k;
int f[(1<<10)+3][1441],t[13];
int ans=1440,maxn;
signed main(){
	freopen("time.in","r",stdin);
	freopen("time.out","w",stdout);
	k=read(),n=read();
	for(int i=0;i<n;i++)t[i]=read();
	f[0][0]=1;
	for(int i=0;i<(1<<n);i++){
		int now=0;
		for(int j=0;j<n;j++)if((i&(1<<j))>0)now+=t[j];
		for(int j=0;j<n;j++){
			if((i&(1<<j))>0||now+t[j]>k)continue; 
			for(int s=0;s<1440;s++){
				f[i|(1<<j)][(s+t[j]+now)%1440]|=f[i][s];
			}
		}
	}
	for(int i=0;i<(1<<n);i++){
		int num=0;
		for(int j=0;j<n;j++)if((i&(1<<j))>0)num++;
		for(int s=0;s<1440;s++){
			if(!f[i][s])continue;
			if(num==maxn)ans=min(ans,s);
			if(num>maxn){
				ans=s;
				maxn=num;
			}
		}
	}
	printf("%d %d\n",maxn,ans);
	return 0;
}
