#include <bits/stdc++.h>
#define int long long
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
	freopen("contain.in","r",stdin);
	freopen("contain.out","w",stdout);
}
void write(__int128 x){
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
const __int128 mod=20190816170251,A=23333;
const int N=1e5+500;
struct node{
	vector<int>b;
	int pos;
	__int128 sum;
	bool operator < (node b) const {
		return sum < b.sum;
	} 
}; 
priority_queue<node>q;
bool cmp(int a,int b){
	return a>b;
}
const int M=3e5+100;
__int128 mu[M];
int t[N];
vector<int>s[N],init2;
signed main(){
	fil();
	int n=read(),m=read(),sum1=0;
	mu[0]=1;
	for(int i=1;i<=m;i++) mu[i]=mu[i-1]*A%mod;
	for(int i=0;i<n;i++) {
		t[i]=read();
		for(int j=0;j<t[i];j++) {
			int x=read();
			s[i].push_back(x);
		}
		sort(s[i].begin(),s[i].end(),cmp);
		init2.push_back(0);
		sum1+=s[i][0];
	}
	q.push(node{init2,0,sum1});
	int cnt=0;
	__int128 ans=0;
	while(!q.empty()) {
		node x=q.top();q.pop();
		int key=0;
		cnt++;
		if(cnt>m) {
			write(ans);
			return 0;
		}
		ans=(ans+x.sum*mu[m-cnt]%mod)%mod;
		for(int i=x.pos;i<n;i++) {
			node nx=x;
			if(nx.b[i]+1<t[i]) {
				nx.sum=(nx.sum-s[i][nx.b[i]]);
				nx.sum+=s[i][nx.b[i]+1];
				nx.b[i]++;
				nx.pos=i;
				q.push(nx);
			}
		}
	}
	
	return 0;
}

