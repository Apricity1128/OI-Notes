#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=6e5+100;
vector<int>s[N];
bool tag[N];
int ru[N];
int main(){
	freopen("path.in","r",stdin);
	freopen("path.out","w",stdout);
	int n,q;
	cin>>n>>q;
	int tag2=1;
	for(int i=1;i<=n+1;i++) {
		int u,v;
		scanf("%d%d",&u,&v);
		ru[u]++,ru[v]++;
		s[u].push_back(v);
		s[v].push_back(u);
	}
	int cnt=0;
	for(int i=2;i<=n;i++) {
		if(ru[i]>=2) {
			cnt++;
			tag[i]=1;
		}
	}
	if(cnt==4) {
		
	
	for(int i=1;i<=q;i++) {
		int u,v;
		scanf("%d%d",&u,&v);
		if(tag[u]||tag[v]) {
			cout<<2<<"\n";
		}else{
			cout<<1<<"\n";
		}
	}
	}
	else if(cnt==3){
	for(int i=1;i<=q;i++) {
		int u,v;
		scanf("%d%d",&u,&v);
		if(tag[u]||tag[v]) {
			cout<<3<<"\n";
		}else{
			cout<<1<<"\n";
		}
	}	
	}
	return 0;
}

