#include<bits/stdc++.h>
using namespace std;
int n,m,k,t,l,r;
int a[5000005];
int maxx,cnt;
int f[5000005][25];
int q[5000005];
int front,rear;
long long sum[5000005];
long long ans; 
void init(){
	t=log2(n);
	for(int j=1;j<=t;j++){
		for(int i=1;i+(1<<j)-1<=n;i++){
			f[i][j]=max(f[i][j-1],f[i+(1<<j-1)][j-1]);
		}
	}
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%d %d %d",&n,&m,&k);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);	
		f[i][0]=a[i];
	}
	init();
	for(int i=m;i<=n;i++){
		t=log2(m);
		l=i-m+1,r=i;
		sum[i]=sum[i-1]+max(f[l][t],f[r-(1<<t)+1][t]);;
	}
	if(m==1){
		cout<<sum[n]+k;
		return 0;
	}
	t=log2(m-1);
	l=1,r=m-1;
	ans=sum[n]+max(k,max(f[l][t],f[r-(1<<t)+1][t]));
	long long res,ret=0;
	l=max(1,1-m+2),r=min(n,1+m-1);
	res=sum[1]+sum[n]-sum[r];
	front=1,rear=1;
	for(int j=max(1,m-1);j<=min(n,1+m-1);j++){
		l=j-m+2,r=j;
		t=log2(m-1);
		ret=ret+max(k,max(f[l][t],f[r-(1<<t)+1][t]));
		q[rear++]=max(k,max(f[l][t],f[r-(1<<t)+1][t]));
	}
	l=max(1,1-m+2),r=min(n,1+m-1);
	ans=max(ans,ret+res);
	for(int i=2;i<=n;i++){
		int ll=max(1,i-m+2),rr=min(n,i+m-1);
		res=sum[i]+sum[n]-sum[rr];
		if(ll>l){
			ret-=q[front];
			front++;
		}
		if(rr>r){
			l=rr-m+2,r=rr;
			t=log2(m-1);
			ret+=max(k,max(f[l][t],f[r-(1<<t)+1][t]));
			q[rear++]=max(k,max(f[l][t],f[r-(1<<t)+1][t]));
		}
		l=ll,r=rr;
		ans=max(ans,res+ret);
	}
	printf("%lld",ans);
	fclose(stdin);
	fclose(stdout);
	return 0;
}
 
