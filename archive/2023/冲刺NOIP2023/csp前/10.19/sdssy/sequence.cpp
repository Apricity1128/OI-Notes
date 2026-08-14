#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
namespace GenHelper
{
    unsigned z1,z2,z3,z4,b;
    unsigned rand_()
    {
    b=((z1<<6)^z1)>>13;
    z1=((z1&4294967294U)<<18)^b;
    b=((z2<<2)^z2)>>27;
    z2=((z2&4294967288U)<<2)^b;
    b=((z3<<13)^z3)>>21;
    z3=((z3&4294967280U)<<7)^b;
    b=((z4<<3)^z4)>>12;
    z4=((z4&4294967168U)<<13)^b;
    return (z1^z2^z3^z4);
    }
}
void srand(unsigned x)
{using namespace GenHelper;
z1=x; z2=(~x)^0x233333333U; z3=x^0x1234598766U; z4=(~x)+51;}
int read()
{
    using namespace GenHelper;
    int a=rand_()&32767;
    int b=rand_()&32767;
    return a*32768+b;
}
void fil(){
	freopen("sequence1.in","r",stdin);
//	freopen("sequence.out","w",stdout);
}
const int N=4000;
int a[N],b[N],c[N];
struct ASK{
	int l,r;
}askk[N];
bool cmp(ASK a,ASK b){
	if(a.l==b.l) return a.r<b.r;
	return a.l<b.l;
}
int tot,n;
struct BIT{
	int tree[N];
	#define lowbit(x) (x&(-x))
	void update(int x,int k){
		while(x<=n) {
			tree[x]=max(tree[x],k);
			x=x+lowbit(x);
		}
		return ;
	}
	int query(int x) {
		int ans=0;
		while(x) {
			ans=max(ans,tree[x]);
			x-=lowbit(x);
		}
		return ans;
	}
	void init() {
		memset(tree,0,sizeof tree);
	}
}t;
signed main(){
//	fil();
	int q,T=0;
	int s;
	cin>>n>>q>>T>>s;
	srand(s);
	for(int i=1;i<=n;i++) {
		scanf("%lld",&a[i]);
		b[i]=a[i];c[i]=a[i];
	}
	sort(b+1,b+1+n);
	tot=unique(b+1,b+1+n)-b-1;
	for(int i=1;i<=n;i++) {
		a[i]=lower_bound(b+1,b+1+tot,c[i])-b;
//		cout<<a[i]<<" ";
	}
//	cout<<endl;
	int lastans=0;		int ans=0;

	for(int i=1;i<=q;i++) {
		int L=(lastans*T+read())%n+1;
		int R=(lastans*T+read())%n+1;
		if(L>R) swap(L,R);
		askk[i]=ASK{L,R};		
		int res=0;
		int maxx=0;
		for(int j=askk[i].l;j<=askk[i].r;j++) {
			maxx=a[j];
			res=max(res,c[j]);
			t.update(a[j],c[j]);
			for(int k=j+1;k<=askk[i].r;k++) {
				int x=t.query(a[k]-1)+c[k]; 
				maxx=max(maxx,a[k]);
				t.update(maxx,x);
				res=max(res,x);
			}
			t.init();
		}
//		cout<<res<<endl;
		t.init();
		ans=ans^res;
//		}
		lastans=res;
	}
	cout<<ans;
	return 0;
}

