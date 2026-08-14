#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
int A[700005],B[700005],C[700005];
struct node{
	int aa,bb,cc;
}d[700005]; 
bool cmp(node a,node b){
	return a.aa==b.aa?a.bb<b.bb:a.aa<b.aa;
}vector<int>vec;
int main(){
	freopen("card.in","r",stdin);
	freopen("card.out","w",stdout);
	int n,a,b,c;
	scanf("%d%d%d%d",&n,&a,&b,&c);
	int ma=0,mb=0,mc=0;
	bool ok=1;
	for(int i=1; i<=n; i++){
		scanf("%d%d%d",&A[i],&B[i],&C[i]);
		if(i>1)ok&=(C[i]==C[i-1]);
		ma=max(ma,A[i]);
		mb=max(mb,B[i]);
		mc=max(mc,C[i]);
		d[i].aa=A[i];
		d[i].bb=B[i];
	}
	if(n<=20){
		int ans=0;
		for(int i=1; i<=a; i++){
			for(int j=1; j<=b; j++){
				for(int k=1; k<=c; k++){
					bool ok=1;
					for(int l=1; l<=n; l++)
						ok&=((i>A[l]&&j>B[l])||(i>A[l]&&k>C[l])||(j>B[l]&&k>C[l])); 
					ans+=ok;
				}
			}
		}cout<<ans<<endl;
	}
	else {
		cout<<0;
	}
//	if(ok){
//		int dela=max(0,a-ma),delb=max(0,b-mb),delc=max(0,c-mc);
//		long long ans=(c-delc)*1ll*dela*1ll*delb;
//		sort(d+1,d+1+n,cmp);
//		int la=n;
//		for(int i=n-1; i>=1; i--){
//			if(d[i].aa>d[la].aa||d[i].bb>d[la].bb){
//				vec.push_back(la);
//				la=i;
//			}
//		}vec.push_back(la);
//		reverse(vec.begin(),vec.end());
//		long long tmp=0;
//		vector<int>va,vb;
//		va.push_back(0);vb.push_back(b);
//		for(int i=0; i<vec.size(); i++){
//			va.push_back(d[vec[i]].aa);
//			vb.push_back(d[vec[i]].bb);
//		}va.push_back(a),vb.push_back(0);
//		for(int i=1; i<va.size()-1; i++){
//			tmp+=(va[i]-va[i-1])*1ll*(vb[i]-vb[i+1]);
//			cout<<va[i]<<" "<<vb[i]<<endl;
//		}tmp*=1ll*delc;
////		cout<<ans<<endl;
//		ans+=tmp;
//		cout<<ans;
//	}
	return 0;
}
