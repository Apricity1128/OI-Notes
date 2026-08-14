#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("plant1.in","r",stdin);
//	freopen("plant.out","w",stdout);
}
const int N=1e5+100,B=1e4+10;
int a[N];
struct node{
	int val,cnt;
};
vector<node>s[N];
int n,w;
int p[N],prime[N];
int main(){
	fil();
	n=read(),w=read();
	for(int i=1;i<=n;i++) a[i]=read();
	p[0]=p[1]=1;
	int cnt=0;
	for(int i=2;i<=B;i++) {
		if(!p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&prime[j]*i<=B;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) break;
		}
	}
	int x=w;
	for(int i=1;i<=cnt&&prime[i]*prime[i]<=x;i++) {
		if(x%prime[i]==0) {
			int ct=0;
			while(x%prime[i]==0) {
				x/=prime[i];
				ct++;	
			}	
			s[0].push_back(node{prime[i],ct});
		}
	}
	if(x>1) s[0].push_back(node{x,1});
	for(int i=1;i<=n;i++) {	
		int x=a[i];
		for(int j=1;j<=cnt&&prime[j]*prime[j]<=a[i];j++) {  //O(n\sqrtn/ln(n))
			if(a[i]%prime[j]==0) {
				int ct=0;
				while(a[i]%prime[j]==0) {
					a[i]/=prime[j];
					ct++;	
				}	
				s[i].push_back(node{prime[j],ct});
				tot[i]=tot[i]*(ct+1);
			}
		}
		if(a[i]>1) s[i].push_back(node{a[i],1});
		a[i]=x;
	}
	for(int i=0;i<=n;i++) {
		cout<<a[i]<<endl;
		for(int j=0;j<s[i].size();j++) {
			cout<<s[i][j].val<<" "<<s[i][j].cnt<<endl;
		}
	}
	priority_queue<double>q; 
	for(int i=0;i<s[0].size();i++) {
		int num=s[0][i].num,cnt=s[0][i].cnt;
		for(int j=1;j<=n;j++) {
			if(a[j]%num!=0) {
				q.push()
			} else{
				
			}
		}
	}
	return 0;
}


