#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5;
int n;
int a[N];
int mn1[N],mx1[N],mn2[N],mx2[N];
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	n=read();
//	cout<<"?????"<<endl;
	for(int i=0;i<=n+1;i++){
		mn1[i]=mn2[i]=mx1[i]=mx2[i]=-0x3f3f3f3f;
	}
//	cout<<"?????"<<endl;
	for(int i=1;i<=n;i++){
		a[i]=read();
		mn1[i]=-a[i]+i;
		mx1[i]=a[i]-i;
		mn2[i]=-a[i]-i;
		mx2[i]=a[i]+i;
	}
/*	for(int i=1;i<=n;i++) {
		cout<<mn1[i]<<" ";
	}
	cout<<endl;
	for(int i=1;i<=n;i++){
		cout<<mx1[i]<<" ";
	}
	cout<<endl;
		for(int i=1;i<=n;i++) {
		cout<<mn2[i]<<" ";
	}
	cout<<endl;
	for(int i=1;i<=n;i++){
		cout<<mx2[i]<<" ";
	}
	cout<<endl;*/
//	cout<<"?????"<<endl;
	for(int i=n;i>=1;i--){
		mx1[i]=max(mx1[i+1],mx1[i]);
		//mx2[i]=max(mx2[i+1],mx2[i]);
	}
//	cout<<"?????"<<endl;
	for(int i=1;i<=n;++i){
		mx2[i]=max(mx2[i-1],mx2[i]);
	}
//	cout<<"?????"<<endl;
	int ans=-0x3f3f3f3f;
	mn2[n+1]=mx1[n+1]=-0x3f3f3f3f;
	for(int i=1;i<=n;++i){
		ans=max(ans,mx1[i]+mn1[i]-1);
	//	cout<<i<<" "<<mx2[i]<<" "<<mn2[i+1]<<endl;
		ans=max(ans,mx2[i]+mn2[i]-1);
	}
	printf("%d\n",ans);
	return 0;
}
