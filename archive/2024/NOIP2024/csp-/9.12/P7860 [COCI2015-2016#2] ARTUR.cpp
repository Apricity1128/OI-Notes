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
const int N=5500;
struct node{
	int x1,y1,x2,y2;
	double k,b;
}a[N];
vector<int>s[N];
int deg[N];
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int x1=read(),y1=read(),x2=read(),y2=read();
		if(x1>x2) {
			swap(x1,x2);
			swap(y1,y2);
		}
		double k=(x1!=x2)?(1.0*(y2-y1))/(1.0*(x2-x1)):(114514);
		a[i]=node{x1,y1,x2,y2,k,-1*k*x1+y1};
	}
	for(int i=1;i<=n;i++) {
//		cout<<i<<" "<<a[i].x1<<" "<<a[i].x2<<endl;
		for(int j=1;j<=n;j++) {
			if(i!=j) {
				if(a[i].x1<=a[j].x1) {
					if(a[i].x2>=a[j].x1) {
						double nb=a[j].x1*(a[i].k)+a[i].b;
						if(a[i].k==114514) {
							nb=a[i].y1;
						}
						if(nb<a[j].y1) {						
							s[i].push_back(j);
							deg[j]++;
						}
					}
				}else{
					if(a[i].x1<=a[j].x2) {
						double nb=a[i].x1*a[j].k+a[j].b;
						if(nb==114514) {
							nb=a[j].y1;
						}
						if(nb>a[i].y1) {
//							cout<<i<<" "<<j<<endl;
							s[i].push_back(j);
							deg[j]++;
						}
					}
				}
			}
		}
	}
	queue<int>q;
	for(int i=1;i<=n;i++) {
		if(deg[i]==0) q.push(i);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		cout<<x<<" ";
		for(int y:s[x]) {
			deg[y]--;
			if(deg[y]==0) q.push(y);
		}
	}
	
	return 0;
}

