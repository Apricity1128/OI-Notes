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
	freopen("ex_sort2.in","r",stdin);
	freopen("sort.out","w",stdout);
}
const int N=5e5+5;
int a[N],n;
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int cnt=0;
	for (int i = 1; i <= n; i++) {
	
	    for (int j = 1; j <= n; j++) {
	    	if (a[i] < a[j])
	            swap(a[i], a[j]),cnt++;}
	        for(int j=1;j<=n;j++) cout<<a[j]<<" ";
	        cout<<endl;
		}
    for(int i=1,mx=a[1];i<=n;i++,mx=max(mx,a[i]))  assert(a[i]==mx);
//	cout<<a[i]<<" ";

cout<<cnt<<endl; 
}
int main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

