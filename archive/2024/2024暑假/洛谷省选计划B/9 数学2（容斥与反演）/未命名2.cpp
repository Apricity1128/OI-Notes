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
const int N=1e5+500;
int sg[N];
set<int>states;
int cnt,prime[N*100],res[N*100];
bool p[N*100];
void ols(int m){
	for(int i=1;i<=m;i++){
		p[i]=1;
	}
	for(int i=2;i<=m;i++){
		if(p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&i*prime[j]<=N;j++){
			p[i*prime[j]]=0;
			if(i%prime[j]==0) {
				res[i]=prime[j];
				break;
			}
		}
	}
}
vector<int> SG(int mp) {
    vector<int>sg(mp+1,0); 
    for (int x=1;x<=mp;x++) {
//    	states.clear();
//        for (int y=1;y<=x;y++) {
//            if (__gcd(x,y)==1) {
//                states.insert(sg[x - y]);
//            }
//        }
//        int mex = 0;
//        while (states.find(mex) != states.end()) {
//            ++mex;
//        }
        sg[x]=res[x]+1;
    }
    return sg;
}
string det(const vector<int>& piles, const vector<int>& sg) {
    int nim_sum = 0;
    for (int pile : piles) {
        nim_sum ^= sg[pile];
    }
    return nim_sum != 0 ? "Alice" : "Bob";
}
void work() {
	int n=read();
    vector<int> piles(n);
    int mp = 0;
    for (int i = 0; i < n; ++i) {
        cin >> piles[i];
        mp = max(mp, piles[i]);
    }
    vector<int>sg =SG(mp);
    cout<<det(piles, sg)<<endl;
} 
int main(){
	ols(1e7+1);
	int T=read();while(T--) work();
	return 0;
}

