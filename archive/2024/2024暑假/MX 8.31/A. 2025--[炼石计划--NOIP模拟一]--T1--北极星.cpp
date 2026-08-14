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
	freopen("polaris.in","r",stdin);
	freopen("polaris.out","w",stdout);
}
const int N=1100;
int a[N];
vector<int>vec[N],tmp;
int calc(int x) {
	if(x==1) {
		tmp.push_back(1);
		return 0;
	}
	if(x%2==0) {
		int s=calc(x/2);
		tmp.push_back(2);tmp.push_back(3);
		s++;
		return s;
	}else{
		int s=calc(x/2);
		tmp.push_back(2);tmp.push_back(3);
		s++;
		tmp.push_back(1);tmp.push_back(3);
		s++;
		return s;
	}
} 
int main(){
	fil();
	int n=read(),sum=0,ans=0;
	for(int i=n;i>=1;i--) {
		a[i]=read();
		sum+=calc(a[i]+sum);
		ans+=tmp.size();
		vec[i]=tmp;tmp.clear();
	}
	for(int i=1;i<=n;i++) {
		for(int x:vec[i]) {
			if(x==1) cout<<'1';
			if(x==2) cout<<'c';
			if(x==3) cout<<'+';
		}
	}
	cout<<endl;
	return 0;	
}

