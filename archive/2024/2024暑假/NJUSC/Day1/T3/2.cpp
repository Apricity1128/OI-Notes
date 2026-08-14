#include "guess.h"
#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

static int n = 1000;
static int Q = 0, err = 0;
static string s;

int ask(string t)
{
    if (t.size() != n) {
        err = 1;
        cerr << "Invalid query: size of t is not n." << endl;
        return -1;
    }
    int score = 0;
    for (int i = 0; i < n; ++i) {
        if (t[i] != '0' && t[i] != '1') {
            err = 1;
            cerr << "Invalid query: t is not a binary string." << endl;
            return -1;
        }
        if (s[i] == t[i])
            score++;
    }
    Q++;
    return score;
}

int main(int argc, char **argv)
{
    int T = 10;
    int total_score = 0;

    int R = 42;
    mt19937 rnd(R);


    cerr << "Please input string length n: " << endl;
    cin >> n;
    s.resize(n);

    cerr << "Random seed is: " << R << endl;

    for (int _ = 0; _ < T; ++_) {
        cerr << "Test " << _ + 1 << ": ";
        cerr.flush();

        for (int i = 0; i < n; ++i) 
            s[i] = '0' + (rnd() & 1);

        Q = 0, err = 0;
        string t = guess(n);
        int score = 0;
        if (err == 0 && t == s) {
            if (Q <= 256)
                score = 100;
            else if (Q == 1000)
                score = 10;
            else if (Q < 1000 && Q > 256)
                score = floor(-0.107 * Q + 127.564);
        }    
//		cout<<"S:"<<s<<endl;

        cerr << "use " << Q << " queries, score = " << score << endl;
        total_score += score;
    }
    cout << "Your final score is: " << (int)(ceil(1.0 * total_score / T)) << endl;
    return 0;
}

using namespace std;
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
