#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e5+100;
ll a[N],n,m;
ll read(){
	ll h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
void file(){
	freopen("fc1.in","r",stdin);
	freopen("fc-2.out","w",stdout);
}
int main(){
//	file();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	for(int i=1;i<=m;i++) {
		ll opt=read(),l=read(),r=read();
		if(opt==1) {
			int k=read();
			for(int j=l;j<=r;j++) {
				a[j]+=k;
			}
		}else{
			double sum=0;
			for(int j=l;j<=r;j++) {
				sum+=a[j];			
			}
			double len=r-l+1;
			double aba=sum/len,ans=0;
			
			for(int j=l;j<=r;j++) {
				double aj=a[j];
				double aa=aj-aba;
				ans+=(aa*aa);
				
			}printf("%.0f\n",floor(ans/len));
//			cout<<)<<endl;
//			printf("%d\n",);
		}
	}
	
	return 0;
}
