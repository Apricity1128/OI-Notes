#include <bits/stdc++.h>

using namespace std;
using i64 = long long;

const int N	 = 18, M = 100;

i64 n, m;
i64 f[1 << N][M];
bool vis[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
	while(n){
	    a[n%10]++;
	    n/=10;
	}

frac[0]=1;
for(int i=1;i<=10;i++){//按照上面说的记录一下每一位的系数    
    frac[i]=frac[i-1]*(a[i-1]+1);
}

f[0][0]=1;

for(int S=0;S<frac[10]-1;S++){//就像是你二进制状压写的是 1<<n 一样，，是全 1 状态
    for(int i=(S==0);i<10;i++){//在填入第一个数字的时候去除前导零，枚举选择哪一种数字
        if(S%frac[i+1]/frac[i]<a[i]){//填入数量限制
            for(int j=0;j<m;j++){//枚举余数
                f[S+frac[i]][(j*10+i)%m]+=f[S][j];
            }
        }
    }
}
    i64 sum=0;
    for(i64 i=1;i<=100;i++) {
    	if(__gcd(i,m)==1) {
    		sum+=f[(1<<sz)-1][i];
		}
    
	}
	cout<<sum<<endl;
    cout << f[(1 << sz) - 1][0] << '\n';
    return 0;
}
