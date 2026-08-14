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
int n;
const int N=2000;
char s[N];
#define ull unsigned long long
ull has[N];
int main(){
	//fil();
	n=read();
	vector<ull>t;
	for(int i=1;i<=n;i++) {
		scanf("%s",s+1);
		int m=strlen(s+1);
		has[0]=1;
		for(int j=1;j<=m;j++) {
			has[j]=has[j-1]*131+(ull)(s[j]);
		}
		t.push_back(has[m]);
	}
	sort(t.begin(),t.end());
	int tot=unique(t.begin(),t.end())-t.begin();
	cout<<tot;
	return 0;
}

