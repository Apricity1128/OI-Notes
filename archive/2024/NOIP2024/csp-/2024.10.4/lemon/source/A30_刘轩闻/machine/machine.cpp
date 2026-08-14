#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
long long n,q,a[500005],b[500005],t,l,r,x,i;
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	cin>>n>>q;
	for(int j=1;j<=q;i++){
		cin>>t;
		if(!t){
			cin>>l>>r>>x;
			if(!x){
				for(int o=l;o<=r;o++){
					a[o]=2;
				}
			}else{
				for(int o=l;o<=r;o++){
					if(l==r){
						a[o]=1;
						break;
					}
					if(a[o]!=2){
						a[o]=-j;
					} 
				}
			}
			for(int k=1;k<=n;k++){
				if(a[k]<0&&b[-a[k]]!=-1){
					if(b[-a[k]]!=0){
						b[-a[k]]=-1;
					}
					b[-a[k]]=k;
				}
			}
			for(int k=1;k<=n;k++){
				if(b[k]>0){
					a[b[k]]=1;
				}
			}
		}else{
			cin>>i;
			if(a[i]==0){
				cout<<"?"<<endl; 
			}else if(a[i]==1){
				cout<<"1"<<endl;
			}else if(a[i]==2){
				cout<<"0"<<endl;
			}
		}
	}
	return 0;
}
