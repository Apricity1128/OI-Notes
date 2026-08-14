#include <bits/stdc++.h>
#define ll long long  
#define lson now<<1 
#define rson now<<1|1 
const int N=4e5+100;
using namespace std; 
int a[N],n,m;                   
map<int,int>pos; 
int cf[N];
void add(int l,int r) {
	cf[r+1]--;
	cf[l]++;
}
int pre[N];
int main() {   
    // setIO("input");    
    // freopen("de.out","w",stdout); 
    cin>>n;  
    for(int i=1;i<=n;++i) { 
        scanf("%d",&a[i]);  
        if(pos.find(a[i])==pos.end()) pre[i]=-n;
        else pre[i]=pos[a[i]];
        pos[a[i]]=i;
    }  
    for(int i=1;i<=n;i++) {
    	int x=pre[i];
    	int len=i-x;;
    	add(1,len-1);
	}
	int sum=0,res;
    for(int i=1;i<=n;i++) {
    	sum+=cf[i];
    	res+=sum;
    	cout<<res<<endl;
	}
        
    
    return 0;
}
