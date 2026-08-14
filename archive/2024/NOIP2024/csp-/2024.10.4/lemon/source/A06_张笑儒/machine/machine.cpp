#include<bits/stdc++.h>
using namespace std;
int n,q;
string ans;
int sum[500005];
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	cin>>n>>q;
	for(int i=1;i<=n;i++) ans[i]='?';
	if(n<=5000){
		while(q--){
			bool opt;
			cin>>opt;
			if(opt==0){
				int l,r,x;
				cin>>l>>r>>x;
				if(x==0){
					for(int i=l;i<=r;i++){
						ans[i]='0';
					}
				}else{
					int flag1=0,flag2=0,mininum;
					for(int i=l;i<=r;i++){
						if(ans[i]=='?'){
							flag1++;
							mininum=i;
						}
						if(ans[i]=='1') flag2=1;
					}if(flag1==1&&!flag2){
						ans[mininum]='1';
					}
				}
			}else{
				int x;
				cin>>x;
				cout<<ans[x]<<"\n";
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

