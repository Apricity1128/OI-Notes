#include <bits/stdc++.h>
using namespace std;
const int N=3e6;
struct node{
    int son[27],fa,len;
}t[N*2];
int cnt,last;
void new_node(int k){
    t[++cnt].len=k;
    t[cnt].fa=-1;
    memset(t[cnt].son,0,sizeof t[cnt].son); 
}
void init(){
    cnt=-1,last=0;
    new_node(0);
}
int sum[N];
vector<int>s[N];
void insert(int c,int key){
    new_node(t[last].len+1);
    int p=last,cur=cnt;
    sum[cur]=1; 
    while(p!=-1&&!t[p].son[c]) {
        s[p].push_back(cur);
        t[p].son[c]=cur,p=t[p].fa;
    }
    if(p==-1) {
        t[cur].fa=0;
    }else{
        //画图理解 
        int q=t[p].son[c];
        if(t[q].len==t[p].len+1) {
            t[cur].fa=q;
        }else{
            new_node(t[p].len+1);
            int nq=cnt;
            for(int i=0;i<26;i++) {
                t[nq].son[i]=t[q].son[i]; //
                if(t[q].son[i]) s[nq].push_back(q);
            }
            t[nq].fa=t[q].fa; //因为nq是最短的一个， 
            t[cur].fa=t[q].fa=nq; //公共后缀 
            while(p>=0&&t[p].son[c]==q) {
                t[p].son[c]=nq,p=t[p].fa; //
                s[p].push_back(nq);
            }   
        }
    }
    last=cur;
//  for(int i=0;i<=cnt;i++){
//      for(int j=0;j<26;j++) {
//          if(t[i].son[j]){
//              int start=i,end=t[i].son[j];
//              printf("%d-(%c)-%d ",start,j+'a',end);
//              printf("father=%d len=%d \n",t[end].fa,t[end].len);
//          }
//      }
//      
//  }
//  cout<<endl;
}
int c[N],id[N],a[N];
int main(){
    string s;
    cin>>s;
    init();
    for(int i=0;i<s.size();i++) {
        insert(s[i]-'a',0);
    }

    long long ans=0;
    for(int i=1;i<=cnt;i++) c[t[i].len]++;
    for(int i=1;i<=cnt;i++) c[i]+=c[i-1];
    for(int i=cnt;i>=1;i--) a[c[t[i].len]--]=i;
    for(int i=cnt;i;i--){
        int p=a[i];
        sum[t[p].fa]+=sum[p];
        if(sum[p]>1) ans=max(ans,1ll*(sum[p])*t[p].len);
    }
    cout<<ans<<endl;
    return 0;
} 
