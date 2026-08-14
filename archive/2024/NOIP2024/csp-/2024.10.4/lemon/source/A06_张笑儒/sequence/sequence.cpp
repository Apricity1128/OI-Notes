#include<bits/stdc++.h>
using namespace std;
int n;
long long a[2000005];
bool flag;
struct node{
	int val,id;
}num[2000005],num1[2000005]; 
bool cmp(node a,node b){
	return a.val>b.val;
}
long long maxx,minn=LONG_LONG_MAX,maxi,mini;
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		if(a[i]>maxx){
			maxx=a[i];
			maxi=i;
		}if(a[i]<minn){
			minn=a[i];
			mini=i;
		}
		num[i].id=i;
		num[i].val=a[i]+i;
		num1[i].id=i;
		num1[i].val=a[i]-i;
	}
	if(n<=5000){
		long long ans=0;
		sort(num+1,num+1+n,cmp);
		sort(num1+1,num1+1+n,cmp);
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				ans=max(ans,max(a[j],a[i])-min(a[j],a[i])-j+i-1);
			}
		}
		cout<<ans;
	}else{
		cout<<maxx-minn-max(maxi,mini)+min(maxi,mini)-1;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
