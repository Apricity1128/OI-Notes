#include <cstdio>
#include <iostream>
#include <bits/stdc++.h>
using namespace std;
int n,q,t,l,r,x,cnt;
int num[500005],d[500005];
char c[500005];
struct node{
	int l,r,x;
}p[500005];
int vis[500005];
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%d%d",&n,&q);
	for(int i=1;i<=n;i++)c[i]='?';
	if(n>5000){
		int sb=-1;
		for(int i=1;i<=q;i++){
		scanf("%d",&t);
		if(t==0){
			scanf("%d%d%d",&l,&r,&x);
			if(x==0){
				d[l]++;
				d[r+1]--;
				sb=0;
			}
			if(x==1){
				p[++cnt].l=l,p[cnt].r=r,p[cnt].x=x;
			}
		}
		else{
			for(int i=1;i<=n;i++){
				num[i]=d[i]+num[i-1];
				if(num[i]>0)c[i]='0';
			}
			for(int i=1;i<=cnt;i++){
				if(vis[i])continue;
				int k=0,cnt=0,f=0;
				for(int j=p[i].l;j<=p[i].r;j++){
					if(c[j]=='?'){
						k=j,cnt++;
					}
					if(c[j]=='1'){
						f=1;
						break;
					}
				}
				if(f==1)continue;
				if(cnt==1){
					c[k]='1';
					vis[i]=1;
				}
			}
			scanf("%d",&x);
			cout<<c[x]<<endl;
		}
	}
	}
	else{
		for(int i=1;i<=q;i++){
		scanf("%d",&t);
		if(t==0){
			scanf("%d%d%d",&l,&r,&x);
			if(x==0){
				for(int i=l;i<=r;i++){
					c[i]='0';
				}
			}
			if(x==1){
				p[++cnt].l=l,p[cnt].r=r,p[cnt].x=x;
				
			}
		}
		else{
			for(int i=1;i<=cnt;i++){
				if(vis[i])continue;
				int k=0,cnt=0,f=0;
				for(int j=p[i].l;j<=p[i].r;j++){
					if(c[j]=='?'){
						k=j,cnt++;
					}
					if(c[j]=='1'){
						f=1;
						break;
					}
				}
				if(f==1)continue;
				if(cnt==1){
					c[k]='1';
					vis[i]=1;
				}
			}
			scanf("%d",&x);
			cout<<c[x]<<endl;
		}
	}
	}
	return 0;
}
