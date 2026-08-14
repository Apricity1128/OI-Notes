#include<iostream>
#include<set>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
#define endl "\n"
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
int n,m,P;
const int N=25;
char s[N];
int nxt[N];
struct Mat{
    const static int S=20;
    static int s;
    ll a[S][S];
    Mat(){
    	memset(a,0,sizeof(a));
	}
    Mat operator*(const Mat& b){
        Mat c;
        for(int i=0;i<s;i++)
            for(int j=0;j<s;j++)
                for(int k=0;k<s;k++)
                    c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j])%P;
        return c;
    }
};
int Mat::s=0;
Mat t;
void fil(int i){
    int j=i;
    set<int> st;
    while(j!=-1){
        if(j+1!=m)t.a[i][j+1]=1-st.count(s[j+1]);
        st.insert(s[j+1]);
        j=nxt[j];
    }
    t.a[i][0]=10-st.size();
}
Mat fpow(Mat a,int b){
    if(b==1)return a;
    if(b&1)return a*fpow(a*a,b/2);
    return fpow(a*a,b/2);
}
signed main(){
	freopen("gt.in","r",stdin);
	freopen("gt.out","w",stdout);
    cin>>n>>m>>P;
    cin>>(s+1);
    Mat::s=m;
    nxt[0]=-1;
    for(int i=1;i<=m;i++){
        int j=nxt[i-1];
        while(j!=-1&&s[j+1]!=s[i])j=nxt[j];
        nxt[i]=++j;
    }
    for(int i=0;i<m;i++){
        fil(i);
    }
    Mat f;
    f.a[0][0]=1;
    f=f*fpow(t,n);
    int res=0;
    for(int i=0;i<m;i++){
        res=(res+f.a[0][i])%P;
    }
    cout<<res<<endl;
    return 0;
}
