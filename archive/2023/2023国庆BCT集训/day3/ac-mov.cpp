#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
int tr[N][26],tot;
int cnt[N],fail[N];
void insert(char *s){
	int u=0;
	for(int i=1;s[i];i++) {
		if(!tr[u][s[i]-'a']) tr[u][s[i]-'a']=++tot;
		u=tr[u][s[i]-'a'];
	}
	cnt[u]++;
}
void build() {
	for(int i=0;i<26;i++) {
		if(tr[0][i]) q.push(tr[0][i]);
	}
	while(!q.empty()) {
		int u=q.front();
		q.pop();
		for(int i=0;i<26;i++) {
			if(tr[u][i]) {
				fail[tr[u][i]]=tr[fail[u]][i];
				q.push(tr[u][i]);
			}else{
				tr[u][i]=tr[fail[u]][i];
			}
		}
	}
}
int main(){
	//fil();

	return 0;
}

