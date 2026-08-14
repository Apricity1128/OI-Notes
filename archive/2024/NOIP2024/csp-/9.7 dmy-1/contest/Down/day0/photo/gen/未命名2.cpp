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
int a[N],cnt[N];
int main(){
//	fil();
	int n=read(),mx=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
		cnt[a[i]]++;
//		mx=max(mx,a[i]);
	}
	for(int i=1;i<=3;i++) {
		if(cnt[i]%2==1) mx=i;
	}
	if(mx<=2) {
		cout<<mx<<endl;
	}else {
		if((cnt[3]%2)==(cnt[2]%2)) {
			puts("1");return 0;
		}
		else if((cnt[3]%2)<=cnt[1]+cnt[2]) {
			puts("2");return 0;
		}else{
			puts("3");return 0;
		}
	}
	return 0;
}

