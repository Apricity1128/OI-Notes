#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,m,op,x,l,r;
int p[500005],q[500005],t[500005];
int cnt;
int vis[500005];
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%d %d",&n,&m);
	memset(vis,-1,sizeof(vis));
	while(m--){
		scanf("%d",&op);
		if(op==1){
			scanf("%d",&x);
			if(vis[x]==-1){
				printf("?");
			}
			else{
				printf("%d",vis[x]);
			}
			printf("\n");
		}
		else{
			scanf("%d %d %d",&l,&r,&x);
			int flag;
			if(x==0){
				for(int i=l;i<=r;i++){
					vis[i]=0;
				}
			}
			else{
				cnt++;
				p[cnt]=l,q[cnt]=r;
			}
			for(int i=1;i<=cnt;i++){
				if(t[i]==1){
					continue;
				}
				t[i]=0;
				for(int j=p[i];j<=q[i];j++){
					if(vis[j]==-1||vis[j]==1){
						t[i]++;
						flag=j;
					}
				}
				if(t[i]==1){
					vis[flag]=1;
				}
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
