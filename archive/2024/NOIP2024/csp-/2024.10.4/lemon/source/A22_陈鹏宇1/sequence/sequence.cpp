#include<iostream>
#include<cstdio>
#include<set>
#include<vector>
#include<algorithm>
using namespace std;
set < long long > nm;
const long long N=2e6+5;
 long long maxn=1e10;
long long n,a[N],maxans=-1,maxa=0; 
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%lld",&n);
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]); 
	}
	if(n<=5000){
		long long maxst=0,maxans1=-1,minst=0;
		for(int l=1;l<=n;l++){
			maxst=a[l],minst=a[l];
			for(int r=l;r<=n;r++){
				maxst=max(maxst,a[r]);
				minst=min(minst,a[r]);
				maxans1=max(maxans1,maxst-minst-(r-l+1));	
			}
		}
		printf("%lld",maxans1);
	}
	else{
	long long l=1,r=0;
	while(l<=n){
		while(r<l){
			r++;
			nm.insert(a[r]);
			maxa=max(maxa,a[r]);
		}
		auto a1=nm.lower_bound(maxa),a2=nm.upper_bound(-maxn);
		long long  tmpmax=*a1,tmpmin=*a2;
		maxans=max(maxans,tmpmax-tmpmin-(r-l+1));
		while((a[r+1]>=tmpmax+1||a[r+1]<=tmpmin-1)&&r+1<=n){
			if(a[r+1]>=tmpmax+1)
			{
				maxans=max(maxans,a[r+1]-tmpmin-(r+1-l+1));
			}
			else if(a[r+1]<=tmpmin-1){
				maxans=max(maxans,tmpmax-a[r+1]-(r+1-l+1));
			}
			r++;nm.insert(a[r]);
			maxa=max(maxa,a[r]);
			tmpmax=*nm.lower_bound(maxa),tmpmin=*nm.upper_bound(-maxn);
		}
		maxans=max(maxans,tmpmax-tmpmin-(r-l+1));
		nm.erase(nm.find(a[l]));
		l++;
	}
	cout<<maxans;	
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
