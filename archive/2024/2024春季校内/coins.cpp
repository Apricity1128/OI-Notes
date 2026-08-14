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
int main(){
	//fil();
	int T=read();while(T--) {
		int n=read();
		string s;
		cin>>s;
		int sum=0;
		for(int i=0;i<s.size();i++) {
			if(s[i]=='U') sum++; 
		}
		if(sum%2==1) {
			puts("YES");
		}else{
			puts("NO");
		}
	}	
	return 0;
}


