#include<iostream>
#include<algorithm>
using namespace std;
const int N=5e5+5;
int n,q,t,l,r,x;
int a[N],s[N];
int L[N],R[N],m;
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>n>>q;
	while(q--){
		cin>>t>>l;
		if(!t){
			cin>>r>>x;
			if(!x){
				for(int j=l;j<=r;j++){
					if(!a[j]){
						a[j]=1;
						for(int k=j;k<=n;k++) s[k]++;
					}
				}
			}
			else{
				L[++m]=l;
				R[m]=r;
			}
			continue;
		}
		if(a[l]){
			cout<<"0\n";
			continue;
		}
		int fl=0;
		for(int i=1;i<=m;i++){
			if(s[R[i]]-s[L[i]-1]==R[i]-L[i]){
				if(L[i]<=l&&l<=R[i]){
					fl=1;
					break;
				}
			}
		}
		if(fl) cout<<"1\n";
		else cout<<"?\n";
	}
	return 0;
}
