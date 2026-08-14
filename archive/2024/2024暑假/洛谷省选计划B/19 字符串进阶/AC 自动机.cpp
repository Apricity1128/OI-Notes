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
const int N=1e6+5;
int n,node,trans[N][26],fail[N],ed[N];
string s;
void insert(string s) {
	int p=0;
	for(char it:s) {
		if(!trans[p][it-'a']) trans[p][it-'a'] =++node;
		p=trans[p][it-'a'];
	}
	ed[p]++;
}
void build() {
	queue<int>q;
	for(int i=0;i<26;i++) if(trans[0][i]) q.push(trans[0][i]);
	while(!q.empty()) {
		int t=q.front();q.pop();
		for(int i=0;i<26;i++) {
			if(trans[t][i]) fail[trans[t][i]]=trans[fail[t]][i],q.push(trans[t][i]);
			else trans[t][i]=trans[fail[t]][i];
		}
	} 
}
int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		cin>>s;
		insert(s);
	}
	int p=0,ans=0;
	cin>>s;
	build();
	for(char it:s) {
		int tmp=p=trans[p][it-'a'];
		while(ed[tmp]!=-1) ans+=ed[tmp],ed[tmp]=-1,tmp=fail[tmp];
	}
	cout<<ans<<endl;
	return 0;
}

