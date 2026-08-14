#include<cstdio>
#include<iostream>
#include<cstring>
#define int long long
using namespace std;
const int N=100;
int n,s,m,k,a[N],b[N];
signed main()
{
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	cin.tie(0),cout.tie(0);
	cin>>n>>s>>m>>k;
	if (s>m) swap(s,m);
	for (int i=1;i<=n;i++) cin>>a[i];
	for (int i=1;i<=n;i++)
	{
		int t;
		if (i<m&&i>=s) t=m-s;
		else t=n-m+s;
		int stp=k%t,now=i;
		while (stp)
		{
			if (now==0) now=n;
			if (now==s) now=m;
			else if (now==m) now=s;
			stp--,now--;
		}
		if (now==0) now=n;
		b[now]=a[i];
	}
	for (int i=1;i<=n;i++) cout<<b[i]<<" ";
	cout<<"\n";
	return 0;
}


/*

4 1 2 3
1 2 3 4

*/
/*

80 33 55 10000000
1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80

*/
