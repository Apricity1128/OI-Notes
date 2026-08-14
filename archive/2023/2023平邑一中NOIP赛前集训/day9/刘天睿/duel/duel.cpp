#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("duel.in","r",stdin);
	freopen("duel.out","w",stdout);
}
int n;
const int N=1e5+100;
int a[N],b[N];
bool check(int x) {
	int l=1,r=1,cnt=0;
	while(l<=n&&r<=n) {
		while(a[l]>b[r]&&r<=n) r++;
		if(r>n) break;
		cnt++;l++;r++;
	}
	if(cnt>=x) return 1;
	return 0;
}

int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	for(int i=1;i<=n;i++) b[i]=read();
	vector<int>p;
	for(int i=1;i<=n;i++) p.push_back(i);
	vector<int>ansp;
	int ans=0;
	for(int i=0;i<n;i++) ansp.push_back(i);
	do{
		int res=0;
		for(int i=1;i<=n;i++) {
			if(b[p[i-1]]>a[i]) {
				res++;
			}	
		}
		if(res>ans) {
			ans=res;
			ansp=p;
		}else if(res==ans) {
			for(int i=0;i<n;i++) {
				if(b[p[i]]>b[ansp[i]]) {
					ansp=p;
					break;
				}else if(b[p[i]]<b[ansp[i]]){
					break;
				}
			}
		}
	}while(next_permutation(p.begin(),p.end()));
	for(int i=0;i<n;i++) cout<<b[ansp[i]]<<" ";
	return 0;
}

