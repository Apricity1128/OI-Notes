#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("polaris2.in","r",stdin);
	freopen("data.out","w",stdout);
}
vector<int>v;
int calc(int goal,int x,int y) {
	if(x==0) {
		v.push_back(1);
		x=1;
	}
	int cnt=0;
	while(x<goal) {
		if(y==0) {
			if(x+x<goal) {
//				puts("?");
				v.push_back(2),y=x;
			}
			else{
				v.push_back(1),y=1;
			} 
		}
		int tot=0;
		while(x+(y*2)-(tot+1)<=goal) {
			y=y*2;
			tot++;
			v.push_back(2);
			v.push_back(3);
		}
//		cout<<x<<" "<<y<<endl;
		x+=y;
		x-=tot;
		y=0;
		v.push_back(3);
		cnt+=tot+1;
	}
	return cnt;
}
const int N=3000;
int a[N];
vector<int>res[N];
int main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	int sum=0,ans=0;
	for(int i=n;i>=1;i--) {
		sum+=calc(a[i]+sum,0,0);
		res[i]=v;
		ans+=v.size();
		v.clear();
	}
//	cout<<ans<<"\n";
	for(int i=1;i<=n;i++) {
		for(int x:res[i]) {
			if(x==1) cout<<'1';
			if(x==2) cout<<'c';
			if(x==3) cout<<'+';
		}
	}
	cout<<endl;
	return 0;
}

