#include <bits/stdc++.h>
#include <cstdio>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("manhattan.in","r",stdin);
	freopen("manhattan.out","w",stdout);
}
struct node{
	int x,y;
};
const int N=1e5+100;
int n,m;
vector<int>a;
vector<int>b;
node tran(int x){
	return node{(x-1)/m+1,(x-1)%m+1};
}
#define aabs(x) ((x<0)?(-x):x)
int c(node u,node v) {
	return abs(u.x-v.x)+abs(u.y-v.y);
}
int calc() {
	int sum=0;
	for(int i=1;i<a.size();i++) {
		sum+=c(tran(a[i]),tran(a[i-1]));
	}
	sum+=c(tran(a[a.size()-1]),tran(a[0]));
	return sum;
}
int main(){
	fil();
	n=read(),m=read();
	if(n==1&&m==1) {
		cout<<0<<endl;
		cout<<1<<" "<<1<<endl;
		return 0;
	}
	int ans=0;
	for(int i=1;i<=n*m;i++) a.push_back(i);
	if(n<=3&&m<=3) {
		do{
			int x=calc();
			if(x>ans){
				b=a;
				ans=x;				
			}
		}while(next_permutation(a.begin(),a.end()));
		cout<<ans<<endl;
		for(int i=0;i<b.size();i++) {
			cout<<tran(b[i]).x<<" "<<tran(b[i]).y<<"\n";
		}
	}
	
	
	return 0;
}

