#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
void fil(){
	freopen("ex_name4.in","r",stdin);	
//	freopen("name.out","w",stdout);
	return ;
}
const int N=2e6+100;
struct node{	
	int son[27],diff,tag,fa,fai,dep;
	int val;
}t[N];
int cnt,n,k;
void insert(char s[]){
	int u=0;
	t[0].fa=-1;
	for(int i=0;i<strlen(s);i++) {
		int x=s[i]-'a'+1;
		if(!t[u].son[x]) t[u].son[x]=++cnt,t[u].diff++,t[cnt].fa=u,t[cnt].fai=x-1+'a',t[cnt].dep=t[u].dep+1;
		u=t[u].son[x];	
		t[u].val++;
	}
	t[u].tag++;
}
int sum,ttt;
stack<int>st; 
void dfs(int x){
	if(ttt) return ;
	sum+=t[x].tag;
	if(t[x].diff+sum+t[x].dep>=k) {
		while(t[x].fa!=-1) {
			st.push(t[x].fai);
			x=t[x].fa;
		}
		while(!st.empty()) {
			cout<<char(st.top());
			st.pop();
		}
		ttt=1;
		return ;
	}
	for(int i=1;i<=26;i++) {
		if(t[x].son[i]) dfs(t[x].son[i]);
	}
}
char s[N];
int main() {
	fil();
	n=read(),k=read();

	for(int i=1;i<=n;i++) {
		scanf("%s",s);
		insert(s);
	}
	dfs(0);
	
//	for(int i=)		
}

