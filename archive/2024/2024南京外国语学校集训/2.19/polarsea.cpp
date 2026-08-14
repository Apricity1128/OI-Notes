#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("polarsea.in","r",stdin);
	freopen("polarsea.out","w",stdout);
}
void dfs(int len,int tot) {
	if(tot>4) return ;
	if(len==6) {
		if(tot!=4) return ;
		for(int i=1;i<=n;i++) {
			for(int j=head[i];j;j=e[j].nxt) {
				if()
			}
		}
	}
}
int work1() {
	int maxx=-1;
	for(int i=1;i<=n;i++) {
		if(l[i]>=0&&l[i]<=2) return false;
		else maxx=max(maxx,l[i]);
	}
	if(maxx==3) {
		for(int i=1;i<=n;i++) {
			if(h[i]==1) v.push_back(i); 
		}		
	}
} 
int main(){
	//fil();
	return 0;
}

