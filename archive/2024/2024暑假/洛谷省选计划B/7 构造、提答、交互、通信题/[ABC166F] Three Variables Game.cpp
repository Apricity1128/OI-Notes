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
const int N=2e5+50;
int n;
string ask[N];
char trans[N][5][5][5];
bool dfs(int x,int a,int b,int c) {
	if(x==n+1) {
		if(a>=0&&b>=0&&c>=0) return 1;
		return 0;
	}
	if(ask[x]=="AB") {
		if(a>0&&dfs(x+1,a-1,b+1,c)) {
			trans[x][a][b][c]='B';
			return 1;
		}
		if(b>0&&dfs(x+1,a+1,b-1,c)) {
			trans[x][a][b][c]='A';
			return 1;
		}
		return 0;
	}
	if(ask[x]=="AC") {
		if(a>0&&dfs(x+1,a-1,b,c+1)) {
			trans[x][a][b][c]='C';
			return 1;
		}
		if(c>0&&dfs(x+1,a+1,b,c-1)) {
			trans[x][a][b][c]='A';
			return 1;
		}
		return 0;
	}
	if(ask[x]=="BC") {
		if(b>0&&dfs(x+1,a,b-1,c+1)) {
			trans[x][a][b][c]='C';
			return 1;
		}
		if(c>0&&dfs(x+1,a,b+1,c-1)) {
			trans[x][a][b][c]='B';
			return 1;
		}
		return 0;
	}
} 
int main(){
//	fil();
	n=read();
	int a=read(),b=read(),c=read();
	if(a+b+c>3) {
		vector<char>ans;
		for(int i=1;i<=n;i++) {
			string s;cin>>s;
			if(s=="AB") {
				if(a+b==0) {
					return puts("No"),0;
				} 
				if(a>b) {
					a--,b++;
					ans.push_back('B');
//					puts("B");
				}else{
					a++,b--;
//			 		puts("A");
					ans.push_back('A');
				}
			}
			if(s=="AC") {
				if(a+c==0) {
					return puts("No"),0;
				} 
				if(a>c) {
					a--,c++;
					ans.push_back('C');
//					puts("B");
				}else{
					a++,c--;
//			 		puts("A");
					ans.push_back('A');
				}
			}
			if(s=="BC") {
				if(b+c==0) {
					return puts("No"),0;
				} 
				if(b>c) {
					b--,c++;
					ans.push_back('C');
//					puts("B");
				}else{
					b++,c--;
//			 		puts("A");
					ans.push_back('B');
				}
			}
		}
		puts("Yes");
		for(char x:ans) {
			cout<<x<<"\n";
		}
		return 0;
	}
	for(int i=1;i<=n;i++) {
		string s;cin>>s;
		ask[i]=(s);
	}
	if(dfs(1,a,b,c)) {
		puts("Yes");
		for(int i=1;i<=n;i++) {
			cout<<trans[i][a][b][c]<<"\n";
			if(ask[i]=="AB") {
				if(trans[i][a][b][c]=='A') a++,b--;
				else b++,a--;
			}
			if(ask[i]=="BC") {
				if(trans[i][a][b][c]=='B') b++,c--;
				else c++,b--;
			}
			if(ask[i]=="AC") {
				if(trans[i][a][b][c]=='A') a++,c--;
				else c++,a--;
			}
		}
	}else{
		return puts("No"),0;
	}
	return 0;
}

