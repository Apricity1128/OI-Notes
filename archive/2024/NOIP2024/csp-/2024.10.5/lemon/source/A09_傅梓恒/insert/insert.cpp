#include<cmath>
#include<cstdio>
#include<iostream>
using namespace std;
const int N=5e6+100;
typedef long long ll;
ll n,m,A,a[N];
ll f[N][35];
ll m1[N],m2[N],s1[N],s2[N];
ll sum=0;
void ST(){
	int k=log(n)/log(2);
	for(int i=1;i<=n;i++){
		f[i][0]=a[i];
	} 
	for(int j=1;j<=k;j++){
		for(int i=1;i+(1<<j)-1<=n;i++){
			f[i][j]=max(f[i][j-1],f[i+(1<<(j-1))][j-1]);
		}
	}
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%lld%lld%lld",&n,&m,&A);
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
	}
	ST();
	for(int i=1;i<=n-m+1;i++){
		int k=log(m)/log(2);
		m1[i]=max(f[i][k],f[i+m-(1<<k)][k]);
		//cout<<m1[i]<<" ";
		sum+=m1[i];
	}
	//cout<<endl;
	for(int i=1;i<=n-m+2;i++){
		int k=log(m-1)/log(2);
		m2[i]=max(A,max(f[i][k],f[i+m-1-(1<<k)][k]));
		//cout<<m2[i]<<" ";
	}
	//cout<<endl;
	for(int i=1;i<n;i++){
		if(i-m+1<=0){
			s1[i]=s1[i-1]+m1[i];
		}
		else if(i+m-1>n){
			s1[i]=s1[i-1]-m1[i-m+1];
		}
		else{
			s1[i]=s1[i-1]+m1[i]-m1[i-m+1];
		}
		//cout<<s1[i]<<" ";
	}
	//cout<<endl;
	m=m-1;
	for(int i=1;i<=m;i++){
		s2[1]+=m2[i];
	}
	//cout<<s2[1]<<" ";
	for(int i=2;i<n;i++){
		if(i-m<=0){
			s2[i]=s2[i-1]+m2[i];
		}
		else if(i+m>n){
			s2[i]=s2[i-1]-m2[i-m];
		}
		else{
			s2[i]=s2[i-1]+m2[i+1]-m2[i-m];
		}
		//cout<<s2[i]<<" ";
	}
	//cout<<endl;
	//cout<<"sum:"<<sum<<endl;
	ll ans=sum;
	for(int i=1;i<n;i++){
		ans=max(ans,sum-s1[i]+s2[i]);
		//cout<<i<<" "<<s1[i]<<" "<<s2[i]<<" "<<ans<<endl;
	}
	printf("%lld\n",max(ans,max(sum+m2[1],sum+m2[n-m+1])));
	return 0;
}
/*
3 2 50
60 100 70

5 3 70
60 90 110 50 80

5 2 70
60 90 110 50 80
*/
