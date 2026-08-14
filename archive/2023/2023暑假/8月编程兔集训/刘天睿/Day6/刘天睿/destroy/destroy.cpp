#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
void fil(){
	freopen("destroy.in","r",stdin);
	freopen("destroy2.out","w",stdout);
}
#define int long long
const int N=1e7+100,SN=1e4,M=4e5+100;
int prime[N];
bool p[N];
int n,cnt;
int a[N];
int pan[N];
int maxn;
vector<int>s[N];
struct node
    {
        int x,y;
        node operator+(const node& b)const
        {
            node t;
            if(x==b.x)
            {
                t.x=x;
                t.y=y+b.y;
            }
            else if(y<b.y)
            {
                t.x=b.x;
                t.y=b.y-y;
            }
            else
            {
                t.x=x;
                t.y=y-b.y;
            }
            return t;
        }
    }t[M<<2];
//    int n,a[20005];
//    vector<int> s[20005];
    void build(int R,int l,int 	r)
    {
        if(l==r)
        {
        	if(a[l]==0) {
//        		cout<<"#"<<l;
        		t[R].x=0;
        		t[R].y=0;
			}else{
				t[R].x=a[l];
            	t[R].y=1;
			}
            return;
        }
        int mid=l+r>>1;
        build(R<<1,l,mid);
        build(R<<1|1,mid+1,r);
        t[R]=t[R<<1]+t[R<<1|1];
    }
    node ask(int R,int l,int r,int l1,int r1)
    {
        if(l1==l&&r==r1)return t[R];
        int mid=l+r>>1;
        if(r1<=mid)return ask(R<<1,l,mid,l1,r1);
        if(l1>mid)return ask(R<<1|1,mid+1,r,l1,r1);
        return ask(R<<1,l,mid,l1,mid)+ask(R<<1|1,mid+1,r,mid+1,r1);
    }
void init(){
	p[1]=0;
	memset(p,1,sizeof p);
	//O(1e7)
	for(int i=2;i<=maxn;i++) {
		if(p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&prime[j]*i<=maxn;j++) {
			p[prime[j]*i]=0;
			if(i%prime[j]==0) break;
		}
	}
	//O(prime*log)
	for(int i=1;i<=cnt;i++) {
		int sum=1;
		for(int j=1;sum<=maxn;j++) {
			sum=sum*prime[i];
			if(sum>maxn) break;
			pan[sum]=prime[i];
//			cout<<sum<<endl;
		}
	}
}
int cnt1[M],cnt2[M],cnt0[M];
int calc(int l,int r) {
	int ans=ask(1,1,n,l,r).x;
	int need=cnt0[r]-cnt0[l-1];
	int happe=(upper_bound(s[ans].begin(),s[ans].end(),r)-lower_bound(s[ans].begin(),s[ans].end(),l));	 
	//log n
//	return 0;
	if(cnt2[r]-cnt2[l-1]==0&&happe==need) {
		return -1;
	}
	if(happe<=((need+1)/2)) {
		return (need+1)/2+cnt1[r]-cnt1[l-1];
	}else{
		return happe+cnt1[r]-cnt1[l-1];
	}
	
}
signed main(){
	fil();
//	cout<<-1;
//	freopen("a.in","r",stdin);
	n=read();
	int q=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();		maxn=max(maxn,a[i]);
	}		
	init();
	for(int i=1;i<=n;i++) {
		cnt0[i]=cnt0[i-1],cnt1[i]=cnt1[i-1],cnt2[i]=cnt2[i-1];
		if(pan[a[i]]) {
			a[i]=pan[a[i]];
			cnt0[i]++;
		}
		else if(a[i]==1) a[i]=0,cnt1[i]++;
		else {
//			cout<<i<<endl;
			a[i]=0,cnt2[i]++;
		}
	}
	for(int i=1;i<=n;i++) {
		if(a[i]!=0) s[a[i]].push_back(i);
	}
	build(1,1,n);
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		printf("%lld\n",calc(l,r));
	}
	
	return 0;
}

