#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
string s[N];
string text;
int border[N];
void init(int x){
	int l2=s[x].size();
	for(int i=0;i<l2;i++){
		border[i]=0;
	}
	return ;
}
void get_border(int x){ 
	//S=text,P=s[x]
	init(x);
	int l2=s[x].size();
	for(int i=1;i<l2;i++){
		int j=border[i];
		while(j&&s[x][i]!=s[x][j]) j=border[j];
		if(s[x][i]==s[x][j]) border[i+1]=j+1;
		else border[i+1]=0;
	}
}
int kmp(int x){
	int ans=0;
	get_border(x);
	int j=0;
	int last=-1,lastjing=0;
	int l1=text.size(),l2=s[x].size();
	for(int i=0;i<l1;i++) {
		if(text[i]=='#') lastjing=i;
		while(j&&text[i]!=s[x][j]) j=border[j];
		if(text[i]==s[x][j]) j++;
		if(j==l2) {
			if(last<lastjing) {
				ans++;
			}
			last=i-l2+1;
		}
	}
	return ans;
}
int ans[N];
void file(){
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
int main(){
	file();
	int n=read();
	for(int i=1;i<=n;i++) {
		getline(cin,s[i]);
//		getline(cin,s[i])
//		cin>>s[i];
	}
	int q=read();
	text="#";
	for(int i=1;i<=q;i++) {
		int opt=read();
		if(opt==1) {
			string t;
			getline(cin,t);
			text=text+t;
			text=text+"#";
		}else{
			int x=read();
			for(int j=1;j<=n;j++) {
				ans[j]+=kmp(j);
			}	
			text="#";
			printf("%d\n",ans[x]);
		}
	}
	return 0;
}
