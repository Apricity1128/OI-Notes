#include<bits/stdc++.h>
#define maxn 1010
using namespace std;
int T,n,k;
int a[maxn],b[maxn],c[maxn],ans=0;
int rd(){
	int f=1,s=0;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch<='9'&&ch>='0'){
		s=(s<<3)+(s<<1)+ch-'0';
		ch=getchar();
	}
	return s*f;
}
void dfs(int cur){
	if(cur==n+1)return;
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			for(int k=i;k<=j;k++){
				b[k]=a[k];
				c[k]=a[k];
			}
			sort(b+i,b+j+1);
			for(int k=i;k<=j;k++){
				a[k]=b[(i+j+1)/2];
			}
			int minn=2147483647;
			for(int k=1;k<=n;k++){
				minn=min(minn,a[k]);
			}
			ans=max(ans,minn);
			dfs(cur+1);
			for(int k=i;k<=j;k++){
				a[k]=c[k];
			}
		}
	}
}
int main(){
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout); 
	scanf("%d",&T);
	while(T--){
		n=rd();k=rd();
		ans=2147483647;
		for(int i=1;i<=n;i++){
			a[i]=rd();
			ans=min(ans,a[i]);
		}
		dfs(1);
		cout<<ans<<endl;
	}
	return 0;
}
