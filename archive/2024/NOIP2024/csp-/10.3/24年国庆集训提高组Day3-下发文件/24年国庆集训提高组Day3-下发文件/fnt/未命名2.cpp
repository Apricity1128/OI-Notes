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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+500;
int a[N],b[N],n,m,q,pos[N],pre[N],nxt[N],tag[N];
set<int>st[N];
void work() {
	n=read(),m=read(),q=read();
	int tot=0;
	for(int i=1;i<=n+m;i++) tag[i]=0;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) pos[a[i]]=i,pre[a[i]]=a[i-1],nxt[a[i]]=a[i+1];
	nxt[a[n]]=n+1;
	
	for(int i=1;i<=n+1;i++) st[i].clear();
//	st[i].insert(2*n+2);
	st[0].clear();
	st[0].insert(0);
	
	for(int i=m+1;i<=m+n;i++) {
		b[i]=a[i-m];
		st[b[i]].insert(i);
	}
	for(int i=1;i<=m;i++) {
		b[i]=read();
		st[b[i]].insert(i);
	}
	for(int i=1;i<=m+n;i++) {
		if(*(st[pre[b[i]]].begin())<*(st[b[i]].begin())) {
			if(tag[b[i]]==0) tot++;
			tag[b[i]]=1;
		}else{
			if(tag[b[i]]==1) tot--;
			tag[b[i]]=0;
		}
	}
	if(tot==n) {
		puts("YA");
	}else puts("TIDAK");
	
	for(int i=1;i<=q;i++) {
		int x=read(),y=read();
		st[b[x]].erase(x);st[y].insert(x);
		
		if(nxt[b[x]]<=n) {
			if(*(st[nxt[b[x]]].begin())<*(st[b[x]].begin())) {
				if(tag[nxt[b[x]]]!=0) tot--;
				tag[nxt[b[x]]]=0;
			}else{
				if(tag[nxt[b[x]]]!=1) tot++;
				tag[nxt[b[x]]]=1;
			}
		}
		if(pre[b[x]]>=0) {
			if(*(st[pre[b[x]]].begin())<*(st[b[x]].begin())) {
				if(tag[b[x]]==0) tot++;
				tag[b[x]]=1; 
			}else{
				if(tag[b[x]]==1) tot--;
				tag[b[x]]=0;
			}
		}
		b[x]=y;
		if(pre[y]>=0) {
			if(*(st[pre[y]].begin())>*(st[y].begin())) {
				if(tag[y]!=0) tot--;
				tag[y]=0;
			}else{
				if(tag[y]==0) tot++;
				tag[y]=1;
			}
		}
		
		if(nxt[y]<=n) {
			if(*(st[nxt[y]].begin())>*(st[y].begin())) {
				if(tag[nxt[y]]==0) tot++;
				tag[nxt[y]]=1;
			} else{
				if(tag[nxt[y]]==1) tot--;
				tag[nxt[y]]=0;
			}
		}
		if(tot==n) {
			puts("YA");
		}else puts("TIDAK");
	}
	return ;

}
int main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}

