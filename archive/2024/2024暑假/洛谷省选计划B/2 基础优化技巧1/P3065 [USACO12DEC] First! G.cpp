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
const int N=3e5+500;
string s[N];
struct trie{
	int ch[N][26],siz[N],cnt=1;
	vector<int>tag[N],g[26];
	void insert(int id) {
		int x=1;
		for(int i=0;i<s[id].size();i++) {
			siz[x]++;
			if(!ch[x][s[id][i]]) ch[x][s[id][i]]=++cnt;
			x=ch[x][s[id][i]];
		}
		siz[x]++,tag[x].push_back(id);
	}
	int inv[N];
	bool popsort() {
		for(int i=0;i<26;i++) inv[i]=0;
		for(int i=0;i<26;i++) {
			for(int j:g[i]) inv[j]++;
		}
		queue<int>q;
		for(int i=0;i<26;i++) if(inv[i]==0) q.push(i);
		int cnt=0;
		while(!q.empty()) {
			int x=q.front();q.pop();cnt++;
			for(int y:g[x]) {
				inv[y]--;
				if(inv[y]==0) q.push(y);
			}
		}
		if(cnt==26) return 0;
		else return 1;
	}
	bool judge(int id) {
		for(int i=0;i<26;i++) g[i].clear();
		int x=1;
		for(int i=0;i<s[id].size();i++) {
			for(int j=0;j<26;j++) {
				if(s[id][i]==j) continue;
				if(ch[x][j]!=0) g[s[id][i]].push_back(j);
			}
			if(tag[x].size()) return 0;
			x=ch[x][s[id][i]];
		}
		if(popsort()) return 0;
		else return 1;
	}
}t;
int main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) cin>>(s[i]);
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) s[i][j]-='a';
		t.insert(i);
	}
	vector<int>v;
	for(int i=1;i<=n;i++) {
		if(t.judge(i)) v.push_back(i);
	}
	cout<<v.size()<<endl;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) s[i][j]+='a';
	}
	for(int x:v) {
		cout<<s[x]<<endl;
	}
	return 0;
}

