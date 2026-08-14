#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
void zfunc(){
	int len=b.size();
	int p=0,k=1,l;
	nxt[0]=n;
	while(p+1<n&&b[p]==b[p+1]) p++;
	nxt[1]=p;
	for(int i=2;i<len;i++) {
		p=k+nxt[k]-1;
		l=nxt[i-k];
		if(i-k+l-1<nxt[k]-1) nxt[i]=l;
		else {
			int j=max(0ll,p-i+1);
			while(i+j<len&&b[i+j]==b[j]) j++;
			nxt[i]=j;
			k=i;
		}
	}
}
int main(){
	
	for(int i=1;i<n;i++) {
		if(cnt1[s[i-1]-'a'] )sumn-=sum[nown],nown--;
		else nown++,sumn+=sum[nown];
		cnt1[s[i-1]-'a']^=1;
		int tot=min(z[i],n-i-1)/i+1;
		int n1=(tot+1)/2,n2=tot/2;
		res+=sumn*n1;
		if(cnt2[s[i-1]-'a']) nown2--;
		else nown2++;
		cnt2[s[i-1]-'a']^=1;
		sum[nown2]++;
		if(nown2<=nown) sumn++;
		res+=bn*n2;
		if(now2<=cn) bn++;
	}

	return 0;
}

