#include <bits/stdc++.h>
using namespace std;
void fil() {
	freopen("rbfight.in","r",stdin);
	freopen("rbfight.out","w",stdout);
}
int read(){
	char c=getchar();int h=0;while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
const int N=3010;
int sr[N*2][N];int sb[N*2][N];

char c[N*2][N];
int n,m;
void work3() {
    int sn = n * m;
    for (int i = 1; i <= sn; i++) {
        for (int j = i + 1; j <= sn; j++) {
            if ((j - i) % 2 == 1)
                sr[i][j] = 1;
        }
    }
	for(int i=1;i<=sn;i++) {
		for(int j=i+1;j<=sn;j++) {
			printf("%d",sr[i][j]);
		}
	}
	puts("");
	for(int i=1;i<=sn;i++) {
		for(int j=i+1;j<=sn;j++) {
			printf("%d",sr[i][j]);
		}
	}
}
const int M=110;
int id[M][M];
int main() {
	fil();
	n=read(),m=read();
	for(int i=1;i<=2*n;i++) {
		for(int j=1;j<=m;j++) {
			scanf(" %c",&c[i][j]);
		}
	}
	int cnt1=0,cnt2=0;
	for(int i=1;i<=2*n;i++) {
		for(int j=1;j<=m;j++) {
			if(c[i][j]=='R') id[i][j]=++cnt1;
			else id[i][j]=++cnt2;
		}	
	}
	
	int sn=n*m;
	if(sn%2==1) return work3(),0;
	for(int i=2;i<=sn;i++) {
		for(int j=i+1;j<=sn;j++) {
			if((j-i)%2==1) sr[i][j]=1;
		}
	}
	for(int i=1;i<=sn-1;i++) {
		for(int j=i+1;j<=sn-1;j++) {
			if((j-i)%2==1) sb[i][j]=1;
		}
	} 
	
	for(int i=2;i<=sn;i++) sr[i][1]=1,sb[i-1][sn]=1;
	
	for(int i=1;i<=sn;i++) {
		for(int j=i+1;j<=sn;j++) {
			printf("%d",sr[i][j]);
		}
	}
	puts("");
	for(int i=1;i<=sn;i++) {
		for(int j=i+1;j<=sn;j++) {
			printf("%d",sb[i][j]);
		}
	}
	return 0;
}
