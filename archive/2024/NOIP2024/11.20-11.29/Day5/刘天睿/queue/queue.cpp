#include <bits/stdc++.h>
#define int long long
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
	freopen("queue.in","r",stdin);
	freopen("queue.out","w",stdout);
}
const int N=5550;
int b[N],id[N];
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int c=read(),a=read();
		int pos=-1;
		for(int j=i-a;j<=i;j++) {
			//before j 
			if(b[j-1]==c||b[j]==c) {
				pos=j;
				for(int k=i;k>=j+1;k--) b[k]=b[k-1],id[k]=id[k-1];
				b[j]=c,id[j]=i;
				break;
			}
		}
		if(pos==-1) b[i]=c,id[i]=i;
	}
	for(int i=1;i<=n;i++) cout<<id[i]<<" ";
	return 0;
}