
#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int s = 0, w = 1; char ch = getchar();
    while(ch < '0' || ch > '9'){ if(ch == '-') w = -1; ch = getchar();}
    while(ch >= '0' && ch <= '9') s = s * 10 + ch - '0', ch = getchar();
    return s * w;
}
const int maxn = 5e4 + 5;
const int maxm = 1e7 + 5;
struct stu{
	int to,nxt;
}se[22500005];
int n,a[maxn],hd[maxm],cnt;
int f[maxn];
int fd(int x){
	if(f[x] == x) return x;
	return f[x] = fd(f[x]);
}
void jia(int x,int y){
	se[++cnt].to = y;
	se[cnt].nxt = hd[x];
	hd[x] = cnt;
}
int main()
{
	freopen("useless.in","r",stdin);
	freopen("useless.out","w",stdout);
	n = read();
	for(int i=1;i<=n;++i) f[i] = i;
	for(int i=1;i<=n;++i) a[i] = read();
	sort(a + 1,a + n + 1);
	int tot = 0;
	for(int i=1;i<=n;++i){
		int xx = sqrt(a[i]);
		for(int j=1;j<=xx;++j){
			if(a[i] % j == 0){
				if(j != 1)
				jia(j,i);
				if(j * j != a[i]){
					jia(a[i]/j,i);
				}
			}
		}
	}
	for(int i=a[n];i>=1;--i){
		int las = 0;
		for(int j=hd[i];j;j=se[j].nxt){
			int v = se[j].to ;
			if(las != 0){
				if(fd(v) != fd(las)){
					tot ++;
					f[fd(v)] = fd(las);
					if(tot == n - 1){
						printf("%d",i);
						return 0;
					}
				}
			}
			las = v;
		}
	}
	printf("1");
}