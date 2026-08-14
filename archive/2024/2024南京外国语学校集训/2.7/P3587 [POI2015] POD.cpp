#include <bits/stdc++.h>
#define int long long
using namespace std;
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   
    }
    return *begin++;   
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
const int N=1e6+500;
int a[N],s[N],l[N],r[N];
struct node{
	int l,r;
}b[N];
bool cmp(node a,node b) {
	return a.r<b.r;
}
int v[N],val[N];
map<int,int>mp,id;
deque<int>q[signed(1e5+500)];
int h[N],t[N];
void work() {
	mp.clear();
	int n=read(),kk=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int cnt=0;
	srand(time(0));
	for(int i=1;i<=n;i++) {
		if(!l[a[i]]) l[a[i]]=i;
		r[a[i]]=i;
	}
	for(int i=1;i<=n;i++) {
		if(l[a[i]]==i&&r[a[i]]==i) v[i]=0;
		else if (r[a[i]]==i) v[i]=val[a[i]];
		else v[i]=(rand()*rand())*1ll*(rand()*rand()*1ll),val[a[i]]^=v[i];
		s[i]=s[i-1]^v[i];
		if(id[s[i]]==0) id[s[i]]=++cnt;
	}
	int sum=0,ans=n+1;
	mp[0]++;
	for(int i=1;i<=n;i++) {
		sum+=mp[s[i]];
		mp[s[i]]++;
		int idd=id[s[i]];	
		while(!q[idd].empty()&&q[idd].back()-(q[idd].front()+(n/2))<=0&&i-(q[idd].front()+(n/2))>=0) {
			ans=min(min(ans,abs(q[idd].back()-(q[idd].front()+(n/2)))),abs(i-(q[idd].front()+(n/2))));
			q[idd].pop_front();
		}
		if(!q[idd].empty()) ans=min(ans,abs(n-2*(i-q[idd].front())));
		q[idd].push_back(i);
	}
	sum--;
	cout<<sum<<" "<<ans<<endl;
}
signed main(){
	work();
	return 0;
}
