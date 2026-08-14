#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<cmath>
#include<algorithm>
#include<vector>
using namespace std;
const int N=2e6+5;
struct pp {
	int num,fl;
} q[N],q1[N];
int n,top,maxx1=-1e9,maxx2=-1e9,a[N];
bool cmp(pp hh,pp mm) {
	if(hh.num==mm.num) return hh.fl<mm.fl;
	return hh.num<mm.num;
}
bool cmp1(pp hh,pp mm) {
	if(hh.num==mm.num) return hh.fl<mm.fl;
	return hh.num>mm.num;
}
int main() {
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(int i=1; i<=n; i++) {
		scanf("%d",&a[i]);
		a[i]=a[i];
		q[i].num=a[i]+i;
		q1[i].num=a[i]-i;
		q[i].fl=q1[i].fl=i;
	}
	sort(q+1,q+n+1,cmp);
	sort(q1+1,q1+n+1,cmp1);
	top=1;
	for(int i=1; i<=n; i++) {
		while(q[top].fl<i) top++;
		maxx1=max(maxx1,a[i]+i-q[top].num );
	}
	top=1;
	for(int i=1; i<=n; i++) {
		while(q1[top].fl<i) top++;
		maxx2=max(maxx2,q1[top].num -(a[i]-i));
	}
	printf("%d",max(maxx1,maxx2)-1);
	return 0;
}
