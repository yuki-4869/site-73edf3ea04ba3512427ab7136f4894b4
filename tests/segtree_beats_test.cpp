#include <bits/stdc++.h>
#include <sys/wait.h>
#include <unistd.h>
using namespace std;
using ll=long long;
using LL=__int128;
using vl=vector<ll>;
#include "DataStructureSegment/segtree_beats.cpp"
static void require(bool good){if(!good)abort();}
static int failures=0;
struct Word{
    string data;
    bool fail=false;
    bool operator==(const Word&)const=default;
};
struct Edit{
    int a,b;
    Edit()=delete;
    Edit(int x,int y):a(x),b(y){}
};
Word word_op(const Word&a,const Word&b){return {a.data+b.data};}
Word word_e(){return {""};}
Word word_map(Edit f,Word s){
    if(s.data.size()>1&&s.data.size()<=4&&(f.a!=1||f.b!=0)){
        ++failures;
        return {"discard this",true};
    }
    for(char&x:s.data)x=char('a'+(f.a*(x-'a')+f.b)%7);
    return s;
}
Edit word_comp(Edit f,Edit g){return Edit(f.a*g.a%7,(f.a*g.b+f.b)%7);}
Edit word_id(){return Edit(1,0);}
using Words=segtree_beats<Word,word_op,word_e,Edit,word_map,word_comp,word_id>;
bool short_word(const Word&x){return x.data.size()<=2;}
void order_test(){
    mt19937 rnd(701);
    Words empty;
    require(empty.empty()&&empty.size()==0&&empty.prod(0,0)==word_e()&&empty.all_prod()==word_e());
    empty.apply(0,0,Edit(1,2));
    require(empty.max_right<short_word>(0)==0&&empty.min_left<short_word>(0)==0);
    Words init(3);
    require(init.size()==3&&init.all_prod()==word_e());
    init.set(1,{"x"});require(init.get(1).data=="x");
    Words deferred(vector<Word>(8,Word{"a"}));
    deferred.apply(0,8,Edit(2,1));
    deferred.apply(0,8,Edit(3,2));
    require(!failures&&deferred.all_prod().data==string(8,'f'));
    require(deferred.get(0).data=="f"&&failures==6);
    require(deferred.min_left<short_word>(7)==5&&deferred.max_right<short_word>(2)==4);
    for(int n=1;n<=65;n++){
        vector<Word> init(n,Word{"a"});
        Words st(init);
        string a(n,'a');
        for(int t=0;t<1000;t++){
            int l=rnd()%(n+1),r=rnd()%(n+1);
            if(l>r)swap(l,r);
            int i=rnd()%n;
            Edit f(rnd()%7,rnd()%7);
            auto change=[&](int j){a[j]=char('a'+((a[j]-'a')*f.a+f.b)%7);};
            switch(rnd()%8){
            case 0:case 1:case 2:
                if(t%5==0){l=0;r=n;}
                st.apply(l,r,f);for(int j=l;j<r;j++)change(j);break;
            case 3:st.apply(i,f);change(i);break;
            case 4:a[i]=char('a'+rnd()%7);st.set(i,{a.substr(i,1)});break;
            case 5:require(st.get(i)==Word{a.substr(i,1)});break;
            case 6:require(st.prod(l,r)==Word{a.substr(l,r-l)});break;
            case 7:{
                string target=a.substr(l,r-l);
                require(st.max_right(l,[&](const Word&s){return target.starts_with(s.data);})==r);
                require(st.min_left(r,[&](const Word&s){return target.ends_with(s.data);})==l);
            }}
            require(st.all_prod()==Word{a});
        }
    }
}
template<class G> void stops(G g){
    int fd[2];require(pipe(fd)==0);
    pid_t pid=fork();require(pid>=0);
    if(pid==0){
        close(fd[0]);dup2(fd[1],1);dup2(fd[1],2);close(fd[1]);g();_exit(0);
    }
    close(fd[1]);char c;
    require(read(fd[0],&c,1)==0);close(fd[0]);
    int status;require(waitpid(pid,&status,0)==pid);
    require(WIFSIGNALED(status)&&WTERMSIG(status)==SIGABRT);
}
void invalid_test(){
    Words s(1);
    stops([]{Words x(-1);});
    stops([]{Words x(INT_MAX);});
    stops([&]{s.get(-1);});
    stops([&]{s.set(1,{"a"});});
    stops([&]{s.prod(1,0);});
    stops([&]{s.apply(1,Edit(1,1));});
    stops([&]{s.apply(0,2,Edit(1,1));});
    stops([&]{s.max_right(1,[](Word){return false;});});
    stops([&]{s.min_left<short_word>(2);});
    stops([&]{s.set(0,{"",true});});
    stops([]{Words x(vector<Word>{{"a",true}});});
    stops([&]{s.set(0,{"ab"});s.apply(0,Edit(1,1));});
}
void cap_test(){
    struct S{
        ll sum,mx,second;
        int cnt;
        bool fail=false;
        bool operator==(const S&)const=default;
    };
    using F=ll;
    auto e=[](){return S{0,LLONG_MIN,LLONG_MIN,0};};
    auto leaf=[](ll x){return S{x,x,LLONG_MIN,1};};
    auto op=[](S a,S b){
        if(a.mx<b.mx)swap(a,b);
        a.sum+=b.sum;
        if(a.mx==b.mx){a.cnt+=b.cnt;a.second=max(a.second,b.second);}
        else a.second=max(a.second,b.mx);
        return a;
    };
    auto mapping=[](F cap,S s){
        if(s.mx<=cap)return s;
        if(cap<=s.second){s.fail=true;return s;}
        s.sum-=(s.mx-cap)*s.cnt;
        s.mx=cap;
        return s;
    };
    auto composition=[](F f,F g){return min(f,g);};
    auto id=[](){return LLONG_MAX;};
    using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
    int total=0;
    for(int n=0,lim=1;n<=6;n++,lim*=3){
        for(int z=0;z<lim;++z){
            vector<S> v;vl a;
            for(int t=z,i=0;i<n;i++,t/=3){a.push_back(t%3);v.push_back(leaf(t%3));}
            Seg original(v);
            for(int l=0;l<=n;l++)for(int r=l;r<=n;r++)for(ll x=-1;x<=3;x++){
                Seg seg=original;seg.apply(l,r,x);++total;
                for(int i=0;i<=n;i++){
                    S s=e();
                    for(int j=i;j<=n;j++){
                        require(seg.prod(i,j)==s);
                        if(j<n)s=op(s,leaf(l<=j&&j<r?min(a[j],x):a[j]));
                    }
                }
                require(original.all_prod().sum==accumulate(a.begin(),a.end(),0LL));
            }
        }
    }
    int n=200000;
    vector<S> v;for(int i=0;i<n;i++)v.push_back(leaf(i));
    Seg big(v);
    for(ll x=n-1;x>=0;x--){
        big.apply(0,n,x);
        require(big.all_prod().sum==x*(x+1)/2+(n-1-x)*x);
    }
    require(big.get(n-1).mx==0&&big.all_prod().cnt==n);
    cout<<total<<" exhaustive chmin updates, 200000 descending caps\n";
}
int main(){
    order_test();
    invalid_test();
    cap_test();
    cout<<"65000 ordered operations, "<<failures<<" failed mappings, 12 silent stops\n";
}
