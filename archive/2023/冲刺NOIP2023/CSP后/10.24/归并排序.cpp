#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("x.in","r",stdin);
	freopen("x.out","w",stdout);
}
int ans=0;
vector<int> merge(int *a,int *b,int lena,int lenb) {
	int i=1,j=1,k=1;
	vector<int>c;
	while(i<=lena&&j<=lenb) {
		if(a[i]<=b[j]) {
			c.push_back(a[i]);
			i++;
		}else{
			ans+=(lena-i+1);
			c.push_back(b[j]);
			j++;
		}
	}
	for(;i<=lena;i++) c.push_back(a[i]);
	for(;j<=lenb;j++) c.push_back(b[j]);
	return c;
} 
void merge_sort(int *a,int l,int r){
	if(l==r) return ;
	int mid=(l+r)/2;
	merge_sort(a,l,mid),merge_sort(a,mid+1,r);
	vector<int>temp=merge(a+l-1,a+mid,(mid-l+1),(r-mid));
	for(int i=l;i<=r;i++) a[i]=temp[i-l];
}
int a[1000000];
signed main(){
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	merge_sort(a,1,n);
	cout<<ans<<end;
	return 0;
}

