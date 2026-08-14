#include "guess.h"
#include <bits/stdc++.h>
std::string guess(int n)
{string ms;

	string s;
	for(int i=0;i<n;i++) s+='0',ms+='0';
	vector<int>v;
    for(int i=1;i<=n;i++) v.push_back(i-1);
    random_shuffle(v.begin(),v.end());
    int x=ask(s);
    for(int i=0;i<n;i+=2) {
    	int p1=v[i],p2=v[i+1];
    	s[p1]='1',s[p2]='1';
    	int t=ask(s);
    	if(t==x+2) {
    		ms[p1]='1',ms[p2]='1';
		}else if(t==x) {
			s[p1]='0';
			int nt=ask(s);
			if(nt>t) {
				ms[p1]='0',ms[p2]='1';
			}else {
				ms[p1]='1',ms[p2]='0';
			}
		}else {
			ms[p1]='0',ms[p2]='0';
		}
//		cout<<ms<<endl;;
		s[p1]=s[p2]='0';
	}
    return ms;
}
