#include <bits/stdc++.h>
#define int long long
#define db if(0)
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
}
const int N=1e5+100;
struct node{
	int h,a;
	bool is0;
	int cnt;
}t[N];
int n,m,k,p;
bool cmp(node a,node b){
	return a.cnt>b.cnt;
}
int check(int x) {
	int res=0;
	for(int i=1;i<=n;i++) {
		if(t[i].h+m*t[i].a>x) {
			t[i].cnt=(t[i].h+m*t[i].a-x+p-1)/p;//cout<<t[i].cnt<<endl;
			res+=t[i].cnt;
		}
	}
	cout<<m*k-5<<" "<<res<<endl;
//	k=0;
//	if(res>=m*k-5) return 0; 
//	else return 1;
	for(int i=1;i<=m;i++) {
db		cout<<i<<endl;
		int tot=0;
		for(int j=1;j<=k;j++) {
			if(t[j].cnt==0) continue;
db			cout<<j<<" ";
			if(t[j].cnt>(m-i+1)) {
				if(t[j].h>p) {
					t[j].h-=p;
					t[j].cnt--;tot++;if(tot>=k) break;
					if(t[j].cnt>(m-i+1)) {
						if(t[j].h>p) {
							t[j].h-=p;tot++;				
							t[j].cnt--;
							if(t[j].cnt>(m-i+1)) {
							if(tot>=k) break;
								if(t[j].h<p) t[j].h=0,tot++,t[j].cnt--; 
								if(tot>=k) break;
							}
						}	
					}
					
				}
			} else {
				if(t[j].h>p) t[j].h-=p,tot++;
				if(tot>=k) break;
			}
		}
db		cout<<endl;
		for(int j=1;j<=n;j++) {
			t[j].h+=t[j].a;
		}
		sort(t+1,t+1+n,cmp);
	}
	int maxx=0;
	for(int i=1;i<=n;i++) {
		maxx=max(maxx,t[i].h);
	}
	cout<<maxx<<endl;
	if(maxx<=x) return 1;
	return 0;
}
signed main(){
	fil();
	srand(time(0)); 
	int maxx=0;
	n=read(),m=read(),k=read(),p=read();
	for(int i=1;i<=n;i++) {
		int h=read(),a=read();
		t[i]=node{h,a};
		maxx=max(maxx,h+a*m);
	}
	cout<<maxx<<endl; 
//	for(int i=1;i<=100;i++)
	cout<<check(4944548999679)<<endl;
	return 0;
}

