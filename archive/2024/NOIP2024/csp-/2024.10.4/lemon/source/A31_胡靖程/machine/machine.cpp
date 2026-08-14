#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
int n,q,x,l,r,t,k[500005],ansl[500005],ansr[500005],kk;
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	cin>>n>>q;
	for(int i=1;i<=n;i++){
		k[i]=-1;
	}
	for(int i=1;i<=q;i++){
		cin>>t;
		if(t==0){
			cin>>l>>r>>x;
			if(x==0){
				for(int j=l;j<=r;j++){
					k[j]=0;
				}
			}
			else{
				ansl[++kk]=l;
				ansr[kk]=r;
			}
		}
		else{
			cin>>x;
			for(int j=1;j<=kk;j++){
				int cnt=0,flag=0;
				for(int y=ansl[j];y<=ansr[j];y++){
					if(k[y]==-1){
						cnt++;
					}
					if(k[y]==1){
						flag=1;
					}
				}
				if(cnt==1&&flag==0){
					for(int y=ansl[j];y<=ansr[j];y++){
						if(k[y]==-1){
							k[y]=1;
						}
					}
				}
			}
			if(k[x]==-1){
				cout<<"?"<<endl;
			}
			else{
				cout<<k[x]<<endl;
			}
		}
	}
	return 0;
}
