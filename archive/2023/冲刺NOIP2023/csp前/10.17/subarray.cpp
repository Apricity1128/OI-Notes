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
	freopen("subarray.in","r",stdin);
	freopen("subarray.out","w",stdout);
}
struct node{
	int val,pos;
};
bool cmp(node a,node b){
	if(a.val==b.val) return a.pos<b.pos;
	return a.val<b.val;
}
const int N=1010;
int a[N],b[N];
node c[N];
int main(){
	fil();  
	int T=read();
while(T--){
	int n=read();
	vector<node>ans;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=read();
	int anss=-1,tag2=0;
	for(int i=1;i<=n;i++) {
		if(a[i]==b[i]) {
			tag2++;
			continue;
		}
		for(int j=i+1;j<=n;j++) {
			if(a[j]==b[i]) {
				anss=0;
				while(j!=i) {
					int tag=0;
					for(int k=j-1;k>=i;k--) {
						if(a[k]>a[j]) {
							ans.push_back(node{k,j}),sort(a+k,a+j+1),tag=1;
							j--;
							break;
						}
					}
					if(tag==0) {
						anss=-1;
						break;
					}
				}
				break;
			}
		}
		if(anss==-1) break;
	}
	if(anss==-1&&tag2!=n) puts("-1");
	else{
		puts("0");
		cout<<ans.size()<<endl;
		for(int i=0;i<ans.size();i++) {
			printf("%d %d\n",ans[i].val,ans[i].pos);
		}
	}
	ans.clear();
}
	return 0;
}

