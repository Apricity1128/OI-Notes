#include<bits/stdc++.h>
#define ll long long
#define maxn 5000010
using namespace std;
ll n,m,A,a[maxn];
ll q1[maxn],q2[maxn];
ll f1[maxn],f2[maxn],g[maxn];
ll s=0,ans=0;
ll rd(){
	ll s=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		s=(s<<3)+(s<<1)+ch-'0';
		ch=getchar();
	}
	return s*f;
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%d%d%d",&n,&m,&A);
	for(int i=1;i<=n;i++){
		a[i]=rd();
	}
	int l=0,r=0;
	for(int i=1;i<=n;i++){
		while(a[q1[r]]<a[i]&&l<=r)
			--r;
		q1[++r]=i;
		while(l<r&&q1[r]-q1[l]+1>m)
			++l;
		f1[i]=q1[l];
	}
	l=0,r=0;
	for(int i=1;i<=n;i++){
		while(a[q2[r]]<a[i]&&l<=r)
			--r;
		q2[++r]=i;
		while(l<r&&q2[r]-q2[l]+1>m-1)
			++l;
		f2[i]=q2[l];
	}
	for(int i=m;i<=n;i++){
		s+=a[f1[i]];
	}
	//cout<<s;
	for(int i=m;i<=n;i++){
		if(A<a[f1[i]])
			ans=max(ans,s+max(A,a[f2[f1[i]-1]]));	
	}
	ans=max(ans,s+max(a[f2[n]],A));
	ans=max(ans,s+max(a[f2[m-1]],A));
	for(int i=m;i<=n;i++){
		if(f1[i]==f1[i-1])
			g[i]=g[i-1]+1;
		else
			g[i]=1;
	}
	for(int i=m;i<=n;i++){
		if(A>=a[f1[i]]){
			ans=max(ans,s+(A-a[f1[i]])*(g[i]+1));
		}
	}
	printf("%lld\n",ans);
	return 0;
}

