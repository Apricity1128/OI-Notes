#include "testlib.h"
using namespace std;
#define ll long long
int main() {
	registerValidation();
	ll n = inf.readLong(2, 1000000000000000);
	inf.readSpace();
	ll m = inf.readLong(n, 1000000000000000);
	inf.readSpace();
	map <int, int> mp;
	mp[1000003] = 1;
	mp[1000117] = 1;
	mp[1000159] = 1;		
	mp[1000199] = 1;
	int mod = inf.readInt(1, 1000000000);
	if (mp.find(mod)  == mp.end()) ensuref(0, "Wrong Mod!");	
	inf.readEof();
	return 0;
}
