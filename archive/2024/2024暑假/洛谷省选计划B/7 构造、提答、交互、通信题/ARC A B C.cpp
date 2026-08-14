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
const int N=5e5+50;
int pos1;
bool cmp(int a,int b) { //[a<b]
	cout<<"? "<<a<<" "<<pos1<<" "<<b<<endl;
	string s;
	cin>>s;
	if(s=="Yes") {
		return 0;
	}else{
		return 1;
	}
}
int p[N];
void merge(int l,int r) {
	if(l==r) {
		return ;
	}
	int mid=(l+r>>1);
	merge(l,mid);merge(mid+1,r);
	vector<int>t;
	int j,k;
	for(j=l,k=mid+1;j<=mid&&k<=r;) {
		if(cmp(p[j],p[k])) t.push_back(p[j]),j++;
		else t.push_back(p[k]),k++;
	}
	if(j<=mid) for(;j<=mid;j++) {
		t.push_back(p[j]);
	} 
	if(k<=r) for(;k<=r;k++) t.push_back(p[k]);
	int cnt=0;
	for(int x:t) {
		p[cnt+l]=x;cnt++;
	}
}
int a[N];
int main(){
//	fil();
	int n=read();
	int _i=1;
	for(	int i=1,k=2;i<=n&&k<=n;k++) {
		_i=i;
		cout<<"? "<<i<<" "<<i<<" "<<k<<endl;
		string s;
		cin>>s;
		if(s=="Yes") {
			i=k;
		}else{
		}
		_i=i;
	}
	pos1=_i;
	for(int i=1;i<=n;i++) p[i]=i;
	merge(1,n);
	for(int i=1;i<=n;i++) a[p[i]]=i;
	cout<<"! ";for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	cout<<endl;
	
	return 0;
}

