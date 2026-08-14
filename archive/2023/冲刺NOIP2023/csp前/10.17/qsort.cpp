#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("qsort.in","r",stdin);
	freopen("qsort.out","w",stdout);
}
const int N=1e5+100;
int a[N];	vector<int>s;
int mod;vector<int>c;

int partition(int l, int r){
	int x = c[r];
	int i = l;
	for(int j=l;j<r;j++){
		if(c[j] < x){
			swap(c[i], c[j]);
			++i;
		}
	}
	swap(c[i], c[r]);
	return i;
}
void Qsort(int l, int r, int h){
	if(l<r&&h>1){
		int m = partition(l,r);
		Qsort(l,m-1,h-1);
		Qsort(m+1,r,h-1);
	}
	return ;
}
int n;
int main(){
	fil();
	int t=read();
	mod=read();
while(t--) {
	s.clear();
	int n=read(),k=read();
	if(k==1) {
		cout<<1<<endl;
		continue;
	}
	int ans=0;
	for(int i=1;i<=n;i++) s.push_back(i);
	do{
		c=s;
		vector<int>c2=c;
		Qsort(0,n-1,k);
		sort(c2.begin(),c2.end());
		int tag=0;
		for(int i=0;i<n;i++) {
			if(c2[i]!=c[i]) tag=1;
		}
		if(tag==0) ans++;
	}while(next_permutation(s.begin(),s.end()));
	
	cout<<ans<<endl;
}
	return 0;
}
