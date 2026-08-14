#include <bits/stdc++.h>
#define ll long long
#define db if(0)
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
	freopen("icefire2.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n;const int N=4e6+600;
int b[N];
struct fenwick{
	int t[N];
	#define lowbit(x) (x&-x)
	void update(int x,int k) {
		while(x<=n) {
			t[x]+=k;x+=lowbit(x);
		}
	}
	int query(int x) {
		int sum=0;
		while(x) sum+=t[x],x-=lowbit(x);
		return sum;
	}
	
}t1,t2;
void work(){
	int T1=0,x=0,sa=0,sb=t2.query(n);
	if(!t1.query(n)||!t2.query(n)) {
		return puts("Peace"),void();
	}
	for(int i=21;i>=0;i--) {
		if(x+(1<<i)>n) continue;
//		cout<<i<<" "<<sa+t1.t[x+(1<<i)]<<" "<<sb-t2.t[x+(1<<i)]<<endl;
		if(sa+t1.t[x+(1<<i)]<sb-t2.t[x+(1<<i)]) {
//			cout<<i<<endl;
		 	sa+=t1.t[x+(1<<i)],sb-=t2.t[x+(1<<i)];
		 	x+=(1<<i);
		}
	}
//	cout<<sa<<" "<<sb<<endl;
	T1=x;
	int val1=sa*2,g1=t2.query(n)-t2.query(T1+1);
	
	int T2=0;x=0,sb=t2.query(n);
	for(int i=21;i>=0;i--) {
		if(x+(1<<i)>n) continue;
		if(sb-t2.t[x+(1<<i)]>=g1) {
			sb-=t2.t[x+(1<<i)];x+=(1<<i);
		}
	}
	T2=x;
	int val2=min(t1.query(T2),t2.query(n)-t2.query(T1+1))*2;
//	printf("T1:%d val1:%d goal:%d ",b[x],val1,g1);	printf("T2:%d val2:%d\n",b[x],val2);
	if(max(val1,val2)==0) {
		return  puts("Peace"),void();
	}
	if(val1==val2) {
		printf("%d %d\n",b[T2],val1);
	}else if(val1<val2) {
		printf("%d %d\n",b[T2],val2);
	}else if(val1>val2) {
		printf("%d %d\n",b[T1],val1);
	}
}
struct ask{
	int op,typ,x,y;
}s[N];
int main(){
//	fil();
	int Q=read(),cnt=0;
	for(int i=1;i<=Q;i++) {
		int op=read(),typ=read();
		if(op==1) {	
			int x=read(),y=read();
			if(typ==0) s[i]=ask{op,typ,x,y},b[++cnt]=x;
			else s[i]=ask{op,typ,x,y},b[++cnt]=x; //
		} else{
			s[i]=ask{op,typ,0,0};
		}
	}
	sort(b+1,b+1+cnt);
	int tot=unique(b+1,b+1+cnt)-b-1;
	n=tot+1;
	for(int i=1;i<=Q;i++) {
		if(s[i].op==1) {
			int typ=s[i].typ,x=s[i].x,y=s[i].y;
			x=lower_bound(b+1,b+1+tot,x)-b;
//			if(typ==1) a[x]+=y;
			s[i].x=x;
			if(typ==0) {
				t1.update(x,y);
			}else {
				t2.update(x+1,y);
			}
		}else{
			int k=s[i].typ;
//			if(s[k].typ==1) a[s[k].x]-=s[k].y;
			if(s[k].typ==0) t1.update(s[k].x,-s[k].y);
			else t2.update(s[k].x+1,-s[k].y);
		}
		work();
	}
	
	return 0;
}

