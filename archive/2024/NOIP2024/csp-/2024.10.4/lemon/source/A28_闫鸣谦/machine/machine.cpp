#include<iostream>
#include<cstdio>
using namespace std;
int n,q;
int a[500010];
int t[500010];
int tot=1;
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>q;
	for(int i=0;i<=5e5+5;i++){
		a[i]=1;
	}
	while(q--){
		int op;
		cin>>op;
		if(!op){
			int l,r,x;
			cin>>l>>r>>x;
			if(!x){
				for(int i=l;i<=r;i++){
					if(a[i]==0||a[i]==-1){
						continue;
					}
					t[a[i]]--;
					if(t[a[i]]==1){
						if(a[i-1]==a[i]){
							a[i-1]=-1;
						}
						if(a[i+1]==a[i]){
							a[i+1]=-1;
						}
						t[a[i]]--;
					}
					a[i]=0;
				}
			}
			else{
				int idddd;
				tot++;
				for(int i=l;i<=r;i++){
					if(a[i]!=0&&a[i]!=-1){
						a[i]=tot;
						idddd=i;
						t[tot]++;
					}
				}
				if(t[tot]==1){
					a[idddd]=-1;
					t[tot]=0;
				}
			}
		}
		else{
			int id;
			cin>>id;
			if(a[id]==0){
				cout<<0<<"\n";
			}
			else if(a[id]==-1){
				cout<<1<<"\n";
			}
			else{
				cout<<"?\n";
			}
		}
	}
	return 0;
}
