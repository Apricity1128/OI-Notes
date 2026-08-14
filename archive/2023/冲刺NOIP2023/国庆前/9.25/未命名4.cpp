#include <bits/stdc++.h>
using namespace std;
const int N=2e5+100;
char s[N*2];
int p[N*2];
char a[N];
int n; 
int pos[N];int k=0;
void change(){
	n=strlen(a);
	s[k++]='$',s[k++]='#';
	for(int i=0;i<n;i++) s[k++]=a[i],pos[i]=k-1,s[k++]='#';
	s[k++]='&';
	n=k;
}
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int ans;
void manacher(){
	int r=0,c;
	for(int i=1;i<n;i++) {
		if(i<r) p[i]=min(p[c*2-i],p[c]+c-i);
		else p[i]=1;
		while(s[i+p[i]]==s[i-p[i]]) p[i]++;
		if(p[i]+i>r) {
			r=p[i]+i;
			c=i;
		}
		ans=max(ans,p[i]);
	}
}
int st[22][N];
void init(){
	for(int i=1;i<=n;i++) {
		st[0][i]=p[i];
	}
	for(int i=1;i<=19;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			st[i][j]=max(st[i-1][j],st[i-1][j+(1<<(i-1))]);
		}
	}
}
int query(int l,int r) {
	if(r<l) return 0;
	int x=log2(r-l+1);
	return max(st[x][l],st[x][r-(1<<x)+1]);
}
//tjjtcjjttjjktjfttjjt
//01234567890123456789
//ktjfttj
//##t#j#f#t#t#j#j#

//xxxx Sahana
//xxxx xxxxx

bool check(int x,int l,int r){
	if(query(l+x-1,r-x+1)>=x) return 1;
	return 0;
}
int main(){
//	freopen("palindrome.in","r",stdin);
//	freopen("palindrome.out","w",stdout);
	cin>>a;
//tjjtcjjttjjktjfttjjt
//$#t#j#j#t#c#j#j#t#t#j#j#k#t#j#f#t#t#j#j#t#&
	/*
	ktjfttj
	01234
	12345
	&#a#b#a#b#c&
	012345678910
	*/
	change();
	manacher();	cout<<s<<endl;

	init();
	int m=read();
	for(int i=1;i<=m;i++) {
		int l=read()*2+2,r=read()*2+2;
		cout<<s[l]<<" "<<s[r]<<endl;
		int ans=0;
		int L=1,R=n,res=0;
		while(L<=R) {
			int mid=L+R>>1;
//			cout<<mid<<" "<<check(mid,l*2,r*2)<<endl;
			if(check(mid,l,r)) {
				res=mid;
				L=mid+1;
			}else{
				R=mid-1;
			}
		}
		cout<<res-1<<endl;
	}
	return 0;
} 
