#include <bits/stdc++.h>
#define int __int128
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("xor.in","r",stdin);
	freopen("xor.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
//int a[10];
int n,m;
//int vis[10];
//vector<int>s[10];
const int N=1e5+5;
int mi[N];
int a[8000];
vector<int>s[15];
int vis[15];
void dfs(int x) {
	if(vis[x]) return ;
	vis[x]=1;
	for(int y:s[x]) {
		if(!vis[y]) dfs(y);
	}
}
bool check(int k) {
	for(int i=1;i<=k;i++) {
		for(int j=i+1;j<=k;j++) {
			int p=a[i]^a[j];
			for(int t=1;t<=n;t++) s[t].clear();
			int id=0;
			for(int t=1;t<=n;t++) {
				for(int r=1;r<t;r++) {
					id++;
					if(p&mi[id-1]) s[t].push_back(r),s[r].push_back(t); 
				} 
			}
			memset(vis,0,sizeof vis);
			dfs(1);
			for(int t=1;t<=n;t++) if(!vis[t]) return 0;
		}
	}
	return 1;
}
//int ansk;
//int b[13][13];
//set<int>st;
//vector<int>vec;
//void work(int k) {
//	if(k>1)if(!check(k)) {
////			cout<<"!";
////			for(int i=1;i<=k;i++) cout<<a[i]<<" ";cout<<endl;
//			return ;
//	}
////	if(k>5) return ;
////	cout<<k<<endl;
//	if(k==(1<<n-1)) {
//		for(int i=1;i<=k;i++) {
//			memset(b,0,sizeof b);
//			int id=0,e=0;
//			for(int t=1;t<=n;t++) {
//				for(int r=1;r<t;r++) {
//					id++;
//					if(a[i]&(1<<(id-1))) b[t][r]=b[r][t]=1,e++;
//				} 
//			}
////			cout<<e<<endl;
//			if(e==n-1) vec.push_back(a[i]);
//			for(int t=1;t<=n;t++) {
//				for(int r=1;r<=n;r++) {
////					if(b[t][r]==1&&t<r) cout<<t<<" "<<r<<endl; 
////					printf("%d",b[t][r]); 
//				}
//			} 
////			printf("\n");
//		} 
//		cout<<vec.size()<<endl;
//		set<int>q;
//		for(int i=0;i<(1<<n);i++) {
//			int res=0;
//			for(int j=0;j<vec.size();j++) {
//				if(i&(1<<j)) res^=vec[j];
//			}
//			q.insert(res);
//		}
//		cout<<q.size()<<endl;
//		cout<<endl;
//	}
//	ansk=max(ansk,k);
////	for(int i=1;i<=k;i++) cout<<a[i]<<" ";
////	puts("");
//	for(int i=0;i<(1<<m);i++) {
//		if(st.find(i)!=st.end()) continue;
//		st.insert(i);
//		a[k+1]=i;
//		work(k+1);
//		st.erase(i);
//	}
//}
//int trans()
int e[15][15],b[15][15];
void opt(int x) {
	if(x>=10) {
		opt(x/10);
	}
	putchar('0'+x%10);
}
signed main() {
//	fil();
	n=read(),m=(1<<(n-1));
	cout<<(1<<(n-1))<<endl;
	mi[0]=1;
	for(int i=1;i<=66;i++) mi[i]=mi[i-1]*(__int128)2;
	int id=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<i;j++) {
			e[i][j]=id++;
		}
	}
	vector<int>vec;
	for(int i=1;i<=n;i++) {
		int x=0;
		for(int j=1;j<=n;j++) {
			if(i==j) continue;
			if(i>j) x+=mi[e[i][j]];
			else x+=mi[e[j][i]];
		}
		vec.push_back(x);
		ll t=x;
	}
	set<int>st;
	for(int i=0;i<(1<<n);i++) {
		int res=0;
		for(int j=0;j<vec.size();j++) {
			if(i&(1<<j)) res^=vec[j];
		}
		ll r=res;
		st.insert(res);
	}
	int i=0;
	for(int x:st) {
		a[++i]=x;
		memset(b,0,sizeof b);
		int idd=0,e=0;
		for(int t=1;t<=n;t++) {
			for(int r=1;r<t;r++) {
				idd++;
				if(x&(mi[idd-1])) b[t][r]=b[r][t]=1;
			} 
		}
		for(int t=1;t<=n;t++) {
			for(int r=1;r<=n;r++) {
				if(b[t][r]==1) 
				putchar('1');
				else putchar('0');
			}
			putchar('\n');
		} putchar('\n');
//				printf("\n");
	}
	return 0;
}

