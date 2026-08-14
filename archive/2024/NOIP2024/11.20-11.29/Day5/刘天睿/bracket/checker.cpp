#include <bits/stdc++.h>
#define int long long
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
	freopen("bracket.out","w",stdout);
}
const int N=5e6+500;
char s1[N],s2[N];
signed main(){
	//fil();
	freopen("bracket3.in","r",stdin);
	int n=read(),k=read();
	scanf("%s",s1+1);
	freopen("bracket.out","r",stdin);
	scanf("%s",s2+1);
	int sum=0,changesum=0,sum1=0,sum2=0;
	for(int i=1;i<=n;i++) {
		sum+=((s2[i]=='(')?1:-1);
		cout<<i<<" "<<sum<<"\n";
		if(sum<0){
			puts("min<0");
//			return 0;
		}
		if(s2[i]!=s1[i]) changesum++;
		if(s2[i]==')'&&s1[i]=='(') sum2++;
		else if(s1[i]==')'&&s2[i]=='(') sum1++;
	}
	cout<<sum1<<" "<<sum2<<"\n";
	if(sum!=0) puts("sum!=0");
	else if(changesum!=k) puts("change not = k");
	else puts("ok");
	return 0;
}
