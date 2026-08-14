#include <bits/stdc++.h>
#include<windows.h>
using namespace std;
#define ll long long
int main(){
	for(int t=1;t<=100;t++){
		system("summon.exe");
		double c1=clock();
		system("fc-1.exe");
		double c2=clock();
		system("fc-2.exe");
		double c3=clock();
		if(system("fc fc.out fc-2.out")){
			printf("WA on test%d\n",t);
			return 0;
		}else if(c2-c1>1000) {
			printf("TLE on test%d\n",t);
		}else{
			printf("AC on test%d\n",t);
		}
		Sleep(1);
	}
	return 0;
}
