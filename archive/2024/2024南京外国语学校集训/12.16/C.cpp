#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=5e5+100;
char s[N]; 
char maxx[N];
int tong[40];
vector<int>v;
priority_queue<char>v2; 
void work() {
	int n=read(),cnt=0;
	scanf("%s",s+1);
	for(int i=1;i<=n+1;i++) maxx[i]=0;
	for(int i=n;i>=1;i--) {
		maxx[i]=max(maxx[i+1],s[i]);
	}
	v.clear();
	while(!v2.empty()) v2.pop();
	for(int i=1;i<=n;i++) {
		if(s[i]==maxx[i]) {
			v.push_back(i);
			v2.push(-s[i]);
		}
	}
	for(int i=0;i<v.size();i++) {
		if(s[v[i]]!=maxx[1])cnt++;
		s[v[i]]=-v2.top();v2.pop();
//		swap(s[v[i]],s[v[v.size()-1-i]]);
	}
	
	int tag=0;
	for(int j=1;j<=n;j++) {
		if(s[j-1]<=s[j]) continue;
		else {
						tag=1;
						break;
					}
				}
				if(tag==1) {
					printf("-1\n");
					return ;
				}
	if(v.size()==n) cout<<cnt<<endl;
	else printf("%d\n",cnt);
}
int main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}
