#include <bits/stdc++.h>
#define ll long long
#define db if(0)
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_tree2.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e5+505;
int win,n;
int t1[N],t2[N],t3[N],t4[N],siz[N],lian[N];
vector<int>s[N];
void dfs(int x,int fa){
	//
	if(win) return ;
	siz[x]=1;
	int son=0; 
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		son++;
		dfs(y,x);
		siz[x]+=siz[y];
	}
db	cout<<x<<" ";
	if(son==0) {
db		cout<<"leaf\n";
		lian[x]=1;
	}
	else if(son==1) {
db		cout<<"lian?\n";
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i];
			if(y==fa) continue;
			if(lian[y]) lian[x]=1;
		}
//		lian[x]=1;
	}else{
		int tag=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i];
			if(y==fa) continue;
			if(lian[y]==0) {
				tag=0;
				break;
			}			
		}
		if(tag==1) {
db			cout<<"son both lian\n";
			for(int i=0;i<s[x].size();i++) {
				int y=s[x][i];
				if(y==fa) continue;
				for(int j=0;j<s[x].size();j++) {
					int z=s[x][j];
					if(z==fa||z==y) continue;
db					cout<<z<<" "<<y<<endl; 
					if((siz[z]+siz[y]+1)%4==3) {
						win=1;
						break;
					}
				}
//				if(siz[y]%4==0) {
//					t4[x]++;
//					if(t3[x]) {
//					win=1;break;} //t3:3,7,11...
//				}
//				else if(siz[y]%2==0) {
//					t2[x]++;
//					if(t1[x]) {
//						win=1;break;
//					}//t1:1,5,9...
//				}else if(siz[y]%4==3) {
//					t3[x]++;
//					if(t4[x]) {
//						win=1;break;
//					} 
//				}else{ //siz[y]%2==1 :1,5,9...
//					t1[x]++;
//					if(t2[x]) {
//					win=1;
//					break;} //t2:2,6,10
//				}
			}
		}
	}
	if(win) return ;
}
int main(){
//	fil();
	int T=read();
	while(T--) {
		n=read();
		for(int i=1;i<=n;i++) {
			s[i].clear();t1[i]=t2[i]=t3[i]=t4[i]=lian[i]=0;
		}
		for(int i=1;i<n;i++) {
			int u=read(),v=read();
			s[u].push_back(v);
			s[v].push_back(u);
		}
		win=0; 
		int tag=1;
		for(int i=1;i<=n;i++) {
			if(s[i].size()>2) tag=0;
		}
		if(tag==1) {
			if(n%2==1) 	puts("shudedaoli");
			else puts("amiyu");
			continue;
		}
			
		
		dfs(1,0);
		if(win) puts("shudedaoli");
		else puts("amiyu");
	}
	return 0;
}


