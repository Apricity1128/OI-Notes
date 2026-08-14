#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
const int N=5e5+10;
struct node{
	int l,r;
}seq[N];
int n,q,cnt;
int stat[N],vis[N];
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	memset(stat,-1,sizeof(stat));
	scanf("%d%d",&n,&q);
	while(q--){
		int t,l,r,x;
		scanf("%d",&t);
		if(t==0){
			scanf("%d%d%d",&l,&r,&x);
			if(x==0){
				for(int i=l;i<=r;i++){
					stat[i]=0;
				}
			}
			else{
				seq[++cnt].l=l;
				seq[cnt].r=r;
			}
		}
		else{
			scanf("%d",&x);
			for(int i=1;i<=cnt;i++){
				bool f=1;
				int c=0,p=0;
				if(vis[i]){
					continue;
				}
				for(int j=seq[i].l;j<=seq[i].r;j++){
					if(stat[j]==1){
						f=0;
						vis[i]=1;
						break;
					}
					if(stat[j]==-1){
						c++;
						if(c>1){
							f=0;
							break;
						}
						p=j;
					}
				}
				if(f){
					vis[i]=1;
					stat[p]=1;
				}
			}
			if(stat[x]==-1){
				printf("?\n");
			}
			else{
				printf("%d\n",stat[x]);
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
