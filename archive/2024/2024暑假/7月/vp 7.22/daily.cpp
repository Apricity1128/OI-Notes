#include <bits/stdc++.h>
#define ll long long
using namespace std;

#define pii pair<string,int>

#define fi first
#define se second
bool cmp(pii a,pii b) {
	if(a.se==b.se) {
		return a.fi<b.fi;
	}	
	return a.se>b.se;
}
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
map<string,int>mp;
set<string>st;
void work() {
	string name;
	cin>>name;
	int n=read();
	for(int i=1;i<=n;i++) {
		string a,X,Y;
		getline(cin,a);
		for(int j=a.size()-8;j>=0;j--) {
			if(a[j]==' ') {
				Y=a.substr(j+1,a.size()-8-j);
				break;
			}
		}
		for(int j=0;j<a.size();j++) {
			if(a[j]==' ') {
				X=a.substr(0,j);
				st.insert(X),st.insert(Y);
				if(X!=name&&Y!=name) break;
				if(a[j+1]=='p') {
					mp[X]+=15,mp[Y]+=15;
				}else if(a[j+1]=='c') {
					mp[X]+=10,mp[Y]+=10;
				}else if(a[j+1]=='l') {
					mp[X]+=5,mp[Y]+=5;
				}
				break;
			} 
		}
	}
	vector<pii>v;
	for(auto x:st) {
		v.push_back(pii(x,mp[x]));
	}
	sort(v.begin(),v.end(),cmp);
	for(pii x:v) {
		if(x.fi==name) continue;
//		cout<<x.fi<<endl;
		cout<<x.fi<<endl;
	}
} 
int main(){
	//fil();
	int T=1;while(T--) work(); 
	return 0;
}

