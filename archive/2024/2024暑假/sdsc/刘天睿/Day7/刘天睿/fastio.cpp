struct istream{
    static const int L=1<<26;
    char buf[L],*s;
    inline istream(){ s=buf+L; }
    inline char get(){ if(s==buf+L) fread(s=buf,1,1<<26,stdin); return *s++; }
    inline istream & operator >> (int &rhs)
    {
        rhs=0;
        char c=get();
        for(;!isdigit(c);) c=get();
        for(;isdigit(c);) rhs=(rhs<<3)+(rhs<<1)+(c^'0'),c=get();
        return *this;
    }
    inline istream & operator >> (long long &rhs)
    {
        rhs=0;
        char c=get();
        for(;!isdigit(c);) c=get();
        for(;isdigit(c);) rhs=(rhs<<3)+(rhs<<1)+(c^'0'),c=get();
        return *this;
    }
}cin;
struct ostream{
    char buf[1<<26],*s;
    inline ostream(){ s=buf; }
    inline ostream& operator << (int rhs)
    {
        if(rhs<0) *s++='-',rhs=-rhs;
        if(rhs==0) return *s++='0',*this;
        static int w;
        for(w=1;w<=rhs;w*=10);
        for(w/=10;w;w/=10)*s++=(rhs/w)^'0',rhs%=w;
        return *this;
    }
    inline ostream& operator << (const char&rhs){ *s++=rhs;return*this; }
    inline ~ostream(){ freopen(".out","w",stdout),fwrite(buf,1,s-buf,stdout); }
}cout;