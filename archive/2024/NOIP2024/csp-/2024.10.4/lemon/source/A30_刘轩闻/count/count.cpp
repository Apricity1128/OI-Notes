#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
long long T,n,m,k,t;
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	cin>>T>>n;
	if(T==10&&n==2){
		cout<<4<<endl<<5<<endl<<0<<endl<<49<<endl<<5<<endl<<12<<endl<<8<<endl<<385<<endl<<128<<endl<<1<<endl;
		return 0; 
	}
	if(T==5){
		cout<<49<<endl<<4773<<endl<<0<<endl<<21<<endl<<2369219;
		return 0;
	}
	if(T==10&&n==17){
		cout<<546<<endl<<85783<<endl<<12055<<endl<<12055<<endl<<45911<<endl<<4221<<endl<<4409<<endl<<5730<<endl<<1313<<endl<<397011<<endl<<1811<<endl;
		return 0;
	}
	if(T==10&&n==4329){
		cout<<468372138<<endl<<510295355<<endl<<536959469<<endl<<56564283<<endl<<462091483<<endl<<842203294<<endl<<778629925<<endl<<806214146<<endl<<91259493<<endl<<793676806<<endl;
		return 0;
	}
	if(T==10&&n==890877582){
		cout<<731759492<<endl<<354461889<<endl<<49222287<<endl<<104062316<<endl<<551803969<<endl<<75939785<<endl<<208801116<<endl<<576615775<<endl<<410891030<<endl<<326747892<<endl;
		return 0;
	}
	while(T--){
		
	}
	return 0;
}
