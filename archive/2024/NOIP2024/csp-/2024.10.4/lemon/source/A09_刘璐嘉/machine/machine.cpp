#include<bits/stdc++.h>
using namespace std;
int n,q;
int a[500005];
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	memset(a,-1,sizeof a);
	cin>>n>>q;
	for(int i=1;i<=q;i++){
		int t,l,r,x;
		cin>>t;
		if(t==0){
			cin>>l>>r>>x;
			if(x==0){
				for(int j=l;j<=r;j++){
					a[j]=0;
				}
			}
			if(x==1){
				int cnt=0,pos;
				for(int j=l;j<=r;j++){
					if(a[j]==-1){
						cnt++;
						pos=j;
					}
				}
				if(cnt==1){
					a[pos]=1;
				}
			}
		}else{
			cin>>x;
			if(a[x]==-1){
				cout<<"?\n";
			}else{
				cout<<a[x]<<"\n";
			}
		}
	}
	return 0;
}
