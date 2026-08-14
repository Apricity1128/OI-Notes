#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#include<stack>
#include<algorithm>
#include<map>
#include<iomanip>
#include<unordered_map>

#include<bitset>
#include<set>

#include<deque>
#include<cassert>
#include<cstdlib>
#include<cmath>
#include<ctime>
#include<vector>
#include<random>

#define fi first
#define se second
#define pb push_back
#define mk make_pair
#define DBG cerr << __LINE__ << ' ' << __FUNCTION__ << endl

#define DRE default_random_engine
#define UID uniform_int_distribution
#define y0 Y0
#define y1 Y1

#define pi acos(-1)
#define eps (1e-8)
#define endl '\n'

using namespace std;

#define int long long
const int INF = 0x3f3f3f3f;
typedef pair<int,int> PII;
typedef pair<int,PII> PIII;
const int N = 2e6 + 10;
const int M = 1e6 + 10;
const int MOD = 1e9 + 7;

char c[N];
int T, n, top;
char st[N];

namespace s1{
	int solve(){
		int ans = 0;
		for(int l=0;l<n;++l){
			int pos = 0; top = 0;
			for(int r=l;r<n;++r){
				if(c[r] == ')' && (!top || st[top] == ')') || c[r] == '('){
					st[++top] = c[r];
					if(c[r] == ')')	pos = top;
				}else	--top;
				// cout<<l<<" "<<r<<" "<<pos<<" "<<top<<" ";
				if(pos && top-pos)	ans += 1+top-2*min(pos, top-pos);//cout<<1+top-2*min(pos,top-pos)<<endl;
				else	ans += top;// cout<<top<<endl;
			}
		}
		return ans;
	}
}

namespace sa{
	int solve(){
		int ans = 0;
		for(int i=1;i<=n;++i)	ans += i*(n-i+1);
		return ans;
	}
}
namespace sb{
	int solve(){
		int ans = 0;
		for(int l=0;l<n;++l){
			if(c[l] == ')')	ans += n-l;
			else	ans += (n-l+1)/2;
		}
		return ans;
	}
}
namespace sc{
	int solve(int pos){
		int ans = 0;
		for(int l=0;l<pos;++l){
			ans += (1+pos-l)*(pos-l)/2;
			if(n > pos)	ans += (pos-l-1+pos-l-min(n-pos, pos-l))*(pos-l)/2;
			if(n > pos+(pos-l))	ans += pos;
		}
		return ans;
	}
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n>>c;
		bool fa = true, fb = true, fc = true, fd = true;
		 if(n<=5000){ cout<<s1::solve()<<endl; continue; }
		int pos = n, s = 0;
		for(int i=0;i<n;++i){
			if(c[i] == ')')	fa = false;
			if(i != n-1 && c[i] == c[i+1])	fb = false;
			if(i && c[i] == ')')	pos = i;
			if(c[i] == '(')	++s;
		}
		if(pos != n)
			for(int i=0;i<pos;++i)
				if(c[i] == ')')	fc = false;
		if(s > 10)	fd = false;
		if(fa){ cout<<sa::solve()<<endl; continue; }
		if(fb){ cout<<sb::solve()<<endl; continue; }
		if(fc){ cout<<sc::solve(pos)<<endl; continue; }
	}
	return 0;
}
