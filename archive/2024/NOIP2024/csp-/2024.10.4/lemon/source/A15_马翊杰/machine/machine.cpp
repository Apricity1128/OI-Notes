#include<bits/stdc++.h>
using namespace std;
const int N=5e5+5;
int n,qq;
int a[N];
struct node{
	int l,r;
}q[N];
bool cmp(node x,node y){
	if(x.l!=y.l) return x.l<y.l;
	else x.r<y.r;
}
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%d%d",&n,&qq);
	int tot=0;
	for(int i=1;i<=qq;i++){
		int t,l,r,x;
		scanf("%d",&t);
		if(t==1){
			sort(q+1,q+1+tot,cmp);
			for(int j=1;j<=tot;j++){
				int fl=0,fli=0;
				l=q[j].l,r=q[j].r;
				for(int k=l;k<=r;k++){
					if(a[k]==2){
						fl=-1;
						break;
					}
					if(a[k]==0) fli=k;
					if(a[k]==1) fl++;
				}
				if(fl==r-l) a[fli]=2;
			//	cout<<fl<<endl;
			}
			
		//	tot=0;
			scanf("%d",&x);
			if(a[x]==0) printf("?\n");
			else printf("%d\n",a[x]-1);
		}else {
			scanf("%d%d%d",&l,&r,&x);
			if(x==0){
				for(int j=l;j<=r;j++) a[j]=1;
			}else if(x==1){
				q[++tot].l=l;
				q[tot].r=r;
			}
		}
//		for(int j=1;j<=n;j++) cout<<a[j]<<" ";
	//	cout<<endl;
	}
	return 0;
}
