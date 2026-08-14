#include <bits/stdc++.h>
using namespace std;
const int N=(1<<7)+10;
vector<int>v[N];
bool vis[N];
int T[N];
int sum;
int read(){
	char c=getchar();int h=0;while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void query(int x) {
	printf("? %d\n",x);
	fflush(stdout);
	int k=read();
	if(k==0) exit(0);
	for(int i=1;i<=k;i++) {
		int c=read();
		v[x].push_back(c);
	}
}
int check_h(int x,int len,int tag) {
	if(v[x].empty()) query(x),sum++;
	vis[x]=1;
	T[x]=tag;
	if(v[x].size()==1) return len;
	for(int y:v[x]) {
		if(!vis[y]) {
			int t=check_h(y,len+1,tag);
			return t;
		}
	}	
}
int dfs(int x,int len,int tag) {
	if(v[x].empty()) query(x),sum++;
	vis[x]=1;
	T[x]=tag;
	if(v[x].size()==1) return len;
	for(int y:v[x]) {
		if(!vis[y]) {
			int t=dfs(y,len+1,tag);
//			vis[x]=0;
			return t;
		}
	}
	return 0;	
}
void clean_tag(int x,int st) {
	T[x]=0;
	vis[x]=0;
	for(int y:v[x]) {
		if(T[y]==st) clean_tag(y,st);
	}
}
int bfs(int x,int n) {
	queue<int>q;
	q.push(x);
	while(!q.empty()) {
		int x=q.front();q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		if(v[x].size()==2) return x; 
		if(v[x].empty()) {
			if(sum>=16) return x;
			sum++;query(x);
		}if(v[x].size()==2) return x; 
		for(int y:v[x]) {
			if(v[y].size()==2) return y;
			q.push(y);
			
		}
	}
}
int solve(int n) {
	sum=0;
	memset(T,0,sizeof T);
	memset(vis,0,sizeof vis);
	for(int i=1;i<=(1<<n);i++) v[i].clear();
	int x=1;
	query(x);sum++;
	vis[x]=1;
	if(v[x].size()==2) return x;
	if(v[x].size()==1) x=v[x][0];
	if(v[x].empty()) query(x),sum++;
	if(v[x].size()==2) return x;
	int h1=check_h(x,0,1),h2=check_h(x,0,2);
	int h=0;
	memset(vis,0,sizeof vis);
	vis[x]=1;
	if(h1==h2) {
		h=h1;
		for(int y:v[x]) if(!vis[y]) x=y;
	}else if(h1<h2){
		h=h1;
		for(int y:v[x]) if(T[y]==2) x=y;
	}else{
		h=h2;
		for(int y:v[x]) if(T[y]==1) x=y;		
	}
	h++;
	int cnt=2;
	if(v[x].empty()) query(x),sum++;
	while(v[x].size()!=2) {
		if(h>=n-3){
			vis[x]=0;
			return bfs(x,n);
		}
		cnt++;
		int t=dfs(x,0,cnt);
		vis[x]=1;
		if(t>h) {
			h++;
			for(int y:v[x]) {
				if(T[y]==cnt){
					clean_tag(x,cnt);
					vis[x]=1;
					x=y;
					break;
				} 
			} 
		}else{
			h++;
			for(int y:v[x]) {
				if(!vis[y]) {
					x=y;
					break;
				}
			}
		}
	}
	return x;
}
int main() {
	int tt=read();
	while(tt--) {
//		if(tt==498) return 0;
		int h=read();
		if(h==0) exit(0);
		printf("! %d\n",solve(h));
		fflush(stdout);
	}
	return 0;
}
/*
10 10000 1
*/
