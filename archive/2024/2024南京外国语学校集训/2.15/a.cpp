#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //????
    }
    return *begin++;   //???? 
}
#define getchar getc
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("color.in","r",stdin);
	freopen("color.out","w",stdout);
}
const int N=3e5+500;
int a[N],s[N],l[N],r[N];
struct node{
	int l,r;
}b[N];
bool cmp(node a,node b) {
	return a.r<b.r;
}
int v[N],val[N];
map<int,int>mp;
void work() {
	mp.clear();
	int n=read();for(int i=1;i<=n;i++) a[i]=read();
	int cnt=0;
	for(int i=1;i<=n;i++) v[i]=val[i]=s[i]=l[i]=r[i]=0;
	srand(time(0));
	for(int i=1;i<=n;i++) {
		if(!l[a[i]]) l[a[i]]=i;//s[i]++;
		r[a[i]]=i;
	}
//	cout<<tt<<endl;
	for(int i=1;i<=n;i++) {
		if(l[a[i]]==i&&r[a[i]]==i) v[i]=0;
		else if (r[a[i]]==i) v[i]=val[a[i]];
		else v[i]=(rand()*rand())*1ll*(rand()*rand()*1ll),val[a[i]]^=v[i];
//		cout<<v[i]<<" ";
		s[i]=s[i-1]^v[i];
	}
	int sum=0;
	mp[0]++;
	for(int i=1;i<=n;i++) {
		sum+=mp[s[i]];
		mp[s[i]]++;
	}
	cout<<sum<<endl;
}
signed main(){
	fil();
	int T=read();
	while(T--) work();
	return 0;
}
