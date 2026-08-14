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
const int N=5e5+500;
int n,m,cntt;
int tt[N],p[N],cnt[N],b[N],tmp_res[N];
vector<int>vec[N];
int jiao(int l,int r,int nl,int nr) {
	if(l>nl) {
		swap(l,nl);swap(r,nr);
	}	
//	cout<<l<<" "<<r<<" "<<nl<<" "<<nr<<" \n";

	if(nl<=r) {
		if(l<=nl&&nr<=r) {
			return nr-nl+1;
		}
		return r-nl+1;
	}
	return 0;
}
int res[N],t[N*2],s[N*2];
vector<pii>ask[N];
int main(){
	//fil();
	n=read(),m=read();
	int W=1e9+2;
	for(int i=1;i<=m;i++) {
		tt[i]=read(),p[i]=read();
		cnt[p[i]]++;
		vec[p[i]].push_back(tt[i]);
	} 
	for(int i=1;i<=n;i++) sort(vec[i].begin(),vec[i].end());
	for(int i=1;i<=n;i++) {
		for(int j=0;j<vec[i].size();j+=2) {
			b[++cntt]=vec[i][j]-1;
			b[++cntt]=vec[i][j+1]-1;
		}
	}
	sort(b+1,b+1+cntt);
	int tot=unique(b+1,b+1+cntt)-b-1;
	int B=500,rt=0;
	int M=read();
	for(int q=1;q<=M;q++) {
		int a=read(),b=read();
		if(max(cnt[a],cnt[b])<B) {
			int ans=0;
			for(int i=0,j=0;i<vec[a].size()&&j<vec[b].size();i+=2) {
				//(vec[a][i],vec[a][i+1]-1
				int tag=0;
				while(vec[b][j]<=vec[a][i+1]-1&&j<vec[b].size()) {
					ans+=jiao(vec[b][j],vec[b][j+1]-1,vec[a][i],vec[a][i+1]-1);
					j+=2;
					tag=1;
				}
				if(tag==1) j-=2;
			}
			res[q]=ans;
		}else{
			if(cnt[a]<cnt[b]) swap(a,b);
			ask[a].push_back(pii(b,q));
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=0;j<vec[i].size();j+=2) {
			vec[i][j]=lower_bound(b+1,b+1+tot,vec[i][j]-1)-b;
			vec[i][j+1]=lower_bound(b+1,b+1+tot,vec[i][j+1]-1)-b;
		}
	}
	
	for(int i=1;i<=n;i++) {
		if(cnt[i]>=B) {
			for(int k=1;k<=tot;k++) t[k]=0;
			for(int j=0;j<vec[i].size();j+=2) {
				for(int k=vec[i][j]+1;k<=vec[i][j+1];k++) t[k]=b[k]-b[k-1];
			} 
			for(int k=1;k<=tot;k++) s[k]=s[k-1]+t[k];
			for(int j=1;j<=n;j++) {
				if(j==i) continue;
				int ans=0;
				for(int k=0;k<vec[j].size();k+=2) {
					ans+=s[vec[j][k+1]]-s[vec[j][k]];
//					ans+=t.query(rt,1,W,vec[j][k],);
				}
				tmp_res[j]=ans;
			}
			for(pii tmp:ask[i]) {
				res[tmp.se]=tmp_res[tmp.fi];
			}
		}
	}
	for(int i=1;i<=M;i++) {
		cout<<res[i]<<"\n";
	}
	return 0;
}

