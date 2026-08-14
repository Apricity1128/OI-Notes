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
struct node{
	int val,j;
	bool operator < (const node b) const{
		return val>b.val; 
	}
};
priority_queue<node>q;
const int N=2e5+500;
int a[N],b[N];
int main(){
//	fil();
	int n=read(),k=read();
	for(int i=1;i<=)
	return 0;
}

