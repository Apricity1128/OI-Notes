#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
const int N= 1e5+100;
int n,a[N],a1[N],a2[N];
int cnt1,cnt2;
bool check1(int c){
	int l=1,r=cnt1;
//	int last=c-1;
	c--;
	while(l<=r) {
//		cout<<l<<" "<<r<<" "<<c<<endl;
		if(c==0) break;
		if(a1[l]==c) {
			l++;
		}else if(a1[r]==c){
			r--;
		}else{
			return 0;
		}
		c--;
	}
	return 1;
}
bool check2(int c){
	int l=1,r=cnt2;
	c++;
	while(l<=r) {
		if(c==n) break;
		if(a2[l]==c) {
			l++;
		}else if(a2[r]==c){
			r--;
		}else{
			return 0;
		}
		c++;
	}
	return 1;
}
int main(){
	freopen("cookieann.in","r",stdin);
freopen("cookieann.out","w",stdout);
int T;
cin>>T;
//T=1;
while(T--) {
	scanf("%d",&n);
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	//case1:
	int c=a[1];
	cnt1=0,cnt2=0;
	for(int i=2;i<=n;i++) {
		if(a[i]<c) a1[++cnt1]=a[i];
		else a2[++cnt2]=a[i];
	}	
	if(check1(c)&&check2(c)) {
		cout<<"yes\n";
		continue;
	}
	//case2:
	c=a[n],cnt1=0,cnt2=0;
	for(int i=1;i<n;i++) {
		if(a[i]<c) a1[++cnt1]=a[i];
		else a2[++cnt2]=a[i];
	}	
	if(check1(c)&&check2(c)) {
		cout<<"yes\n";
		continue;
	}
	cout<<"no\n";	
}
	return 0;
}
