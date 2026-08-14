#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("palin2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e6+500;
int pos[N],a[N];
int n,c[N];
int work1() {
	int cap=pos[1];
	deque<int>q1,q2;
	vector<char>ans;
	for(int i=2;i<cap;i++) q1.push_back(a[i]);
	for(int i=cap+1;i<=2*n;i++) q2.push_back(a[i]);
//	cout<<q1.size()<<" "<<q2.size()<<endl;
	ans.push_back('L');
	while(1){
		int tag=0;
		if(q1.size()+q2.size()==0) {
			stack<int>st;
			deque<int>vec; for(int i=1;i<=2*n;i++) vec.push_back(a[i]);
			for(char c:ans) {
				printf("%c",c);
				if(c=='L') st.push(vec.front()),vec.pop_front();
				else st.push(vec.back()),vec.pop_back();
			}
			while(!st.empty()) {
				int x=st.top();st.pop();
				if(x==vec.front()) printf("L"),vec.pop_front();
				else printf("R"),vec.pop_back();
			}
			putchar('\n');
			return 1; 	
		}
		if(q1.size()) {
			if(q1.front()==q1.back()&&q1.size()>=2) {
				q1.pop_front(),q1.pop_back();tag=1;
			}else if(q2.size()>=1&&q1.front()==q2.front()) {
				q1.pop_front(),q2.pop_front();tag=1;
			}
		}
		if(tag) {
			ans.push_back('L');
			continue;
		}
		if(q2.size()) {
			if(q1.size()>=1&&q2.back()==q1.back()) {
				q1.pop_back();q2.pop_back();tag=1;
			}else if(q2.size()>=2&&q2.front()==q2.back()) {
				q2.pop_back();q2.pop_front();tag=1;
			}
		}	
		if(tag==0) {
			return 0;
		}
		ans.push_back('R');
	}
}
int work2() {
	int cap=pos[2*n];
	deque<int>q1,q2;
	vector<char>ans;
	for(int i=1;i<cap;i++) q1.push_back(a[i]);
	for(int i=cap+1;i<2*n;i++) q2.push_back(a[i]);
//	cout<<q1.size()<<" "<<q2.size()<<endl;
	ans.push_back('R');
	while(1){
		int tag=0;
		if(q1.size()+q2.size()==0) {
			stack<int>st;
			deque<int>vec; for(int i=1;i<=2*n;i++) vec.push_back(a[i]);
			for(char c:ans) {
				printf("%c",c);
				if(c=='L') st.push(vec.front()),vec.pop_front();
				else st.push(vec.back()),vec.pop_back();
			}
			while(!st.empty()) {
				int x=st.top();st.pop();
				if(x==vec.front()) printf("L"),vec.pop_front();
				else printf("R"),vec.pop_back();
			}
			putchar('\n');
			return 1; 	
		}
		if(q1.size()) {
			if(q1.front()==q1.back()&&q1.size()>=2) {
				q1.pop_front(),q1.pop_back();tag=1;
			}else if(q2.size()>=1&&q1.front()==q2.front()) {
				q1.pop_front(),q2.pop_front();tag=1;
			}
		}
		if(tag) {
			ans.push_back('L');
			continue;
		}
		if(q2.size()) {
			if(q1.size()>=1&&q2.back()==q1.back()) {
				q1.pop_back();q2.pop_back();tag=1;
			}else if(q2.size()>=2&&q2.front()==q2.back()) {
				q2.pop_back();q2.pop_front();tag=1;
			}
		}	
		if(tag==0) {
			return 0;
		}
		ans.push_back('R');
	}
}
void Work() {
	n=read();
	for(int i=1;i<=n;i++) c[i]=0;
	for(int i=1;i<=2*n;i++) {
		a[i]=read();
		if(!c[a[i]]) {
			c[a[i]]=i;
		}else{
			pos[i]=c[a[i]];
			pos[c[a[i]]]=i;
		}
	}
	if(work1()) return ;
	if(work2()) return ;
	puts("-1");
	return ;
}
int main(){
//	fil();
	int T=read();
	while(T--) Work();
	
	//start:
	
	return 0;
}

