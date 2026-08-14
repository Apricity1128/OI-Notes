	#include <bits/stdc++.h>
	using namespace std;
	int read(){
		char c=getchar();int h=0;
		while(!isdigit(c)) c=getchar();
		while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
		return h;
	}
	const int N=6e5+100;
	char c[N];
	#define ull unsigned long long
	ull hash1[N],hash2[N],mi[N];
	ull calc1(int l,int r){
		return hash1[r]-(hash1[l-1]*mi[r-l+1]);
	}
	ull calc2(int l,int r){
		return hash2[l]-hash2[r+1]*mi[r-l+1];
	}
	int n,m;
	void init(){
		mi[0]=1;
		for(int i=1;i<=n;i++){
			mi[i]=mi[i-1]*31;
			hash1[i]=hash1[i-1]*31+c[i]-'a'+1;
		}
		for(int i=n;i>=1;i--) hash2[i]=hash2[i+1]*31+c[i]-'a'+1;
	}
	bool pan(int l,int r){
	//	cout<<calc1(l,r)<<" "<<calc2(l,r) <<endl;
		if(calc1(l,r)==calc2(l,r)) return 1;
		else return false;
	}
	int main() {
		freopen("paper.in","r",stdin);
		freopen("paper.out","w",stdout);
		n=read(),m=read();
		scanf("%s",c+1);
	//	for(int i=1;i<=n;i++) cout<<c[i];
	//	cout<<endl;
		init();
	//	cout<<pan(1,n);
		for(int i=1;i<=m;i++) {
			int l=read(),r=read();
			if(pan(l,r)) {
				printf("TIE\n");
			}else if((r-l)%2==0) {
				printf("PP\n");
			}else if((r-l)%2==1){
				printf("GG\n");
			}
		}
	}
