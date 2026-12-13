#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using LL=__int128;
using vl=vector<ll>;
using vvl=vector<vl>;
using vb=vector<bool>;
#define rep(i,n) for(ll i=0;i<(ll)(n);++i)
#define pb push_back
#include "Graph/functional_graph.cpp"
#include "Graph/binary_lifting.cpp"
#include "Graph/doubling_dag_prod.cpp"
#include "Graph/doubling_dag.cpp"

using U=unsigned long long;
ll add_cost(ll a,ll b){return a+b;}
ll zero_cost(){return 0;}
LL add_wide(LL a,LL b){return a+b;}
LL zero_wide(){return 0;}
string join_path(const string& a,const string& b){return a+b;}
string empty_path(){return {};}
void check(bool ok){if(!ok)abort();}
mt19937 rng(4869);
int functional_count=0,dag_count=0;

void functional(const vl& f){
    ++functional_count;
    int n=f.size();
    vl a(n);
    for(ll& x:a)x=rng()%5;
    DoublingFunctional db(f);
    DoublingFunctionalProd<ll,add_cost,zero_cost> dp(f,a,2);
    int cap=2*n+3;
    vl dest=db.jump_all(cap),sum=dp.prod_all(cap);
    check(dp.jump_all(cap)==dest);
    rep(s,n){
        vl when(n,-1),path;
        ll v=s;
        while(when[v]<0){
            when[v]=path.size();
            path.push_back(v);
            v=f[v];
        }
        ll d=when[v],len=ll(path.size())-d;
        check(db.get_dist(s)==d&&db.get_root(s)==v&&db.get_cycle_len(s)==len);
        check(db.orbit_size(s)==(ll)path.size()&&db.is_cycle(s)==(d==0));
        check(db.get_cycle_pos(s)==db.cycle_pos[v]&&db.get_cycle_id(s)==db.get_cycle_id(v));
        check(db.jump(s,~0ULL)==path[d+(~0ULL-d)%len]);
        rep(i,bit_width((unsigned)n))check(db.get(s,i)==db.jump(s,1ULL<<i));
        check(db.get(s,63)==db.jump(s,1ULL<<63));
        rep(t,n){
            check(db.distance(s,t)==when[t]&&dp.reachable(s,t)==(when[t]!=-1));
            ll u=s,w=t,m=-1;
            for(int k=0;k<=n;k++){
                if(u==w){m=k;break;}
                u=f[u]; w=f[w];
            }
            check(db.meet(s,t)==m&&dp.meet(s,t)==m);
        }
        v=s;
        vl pref{0};
        rep(k,cap+1){
            check(db.jump(s,k)==v&&dp.query(s,k)==make_pair(v,pref[k]));
            if(k==cap)check(dest[s]==v&&sum[s]==pref[k]);
            pref.push_back(pref.back()+a[v]);
            v=f[v];
        }
        for(ll lim:{0LL,ll(rng()%(cap+1)),ll(cap)}){
            for(ll x:{0LL,pref[lim]/2,pref[lim],pref[lim]+1}){
                auto r=upper_bound(pref.begin(),pref.begin()+lim+1,x)-pref.begin()-1;
                auto l=lower_bound(pref.begin(),pref.begin()+lim+1,x)-pref.begin();
                check(dp.max_right(s,lim,[&](ll z){return z<=x;})==U(r));
                check(dp.min_steps_if(s,lim,[&](ll z){return z>=x;})==(l>lim?-1:l));
            }
        }
    }
}

void dag(const vl& f){
    ++dag_count;
    int n=f.size();
    vl a(n);
    for(auto& x:a)x=rng()%5;
    DoublingDag db(f);
    DoublingDagProd<ll,add_cost,zero_cost> dp(f,a);
    int step=rng()%(n+2);
    auto all_dest=dp.jump_all(step);
    rep(s,n){
        vl path{s},pref{0};
        while(f[path.back()]!=-1){
            pref.push_back(pref.back()+a[path.back()]);
            path.push_back(f[path.back()]);
        }
        int h=int(path.size())-1;
        check(db.last(s)==path.back()&&db.depth(s)==h&&dp.depth(s)==h);
        check(db.jump(s,~0ULL)==-1&&all_dest[s]==(step<=h?path[step]:-1));
        rep(k,h+1)check(db.jump(s,k)==path[k]&&dp.query(s,k)==make_pair(path[k],pref[k]));
        check(dp.query(s,h+1)==make_pair(-1LL,0LL));
        rep(i,bit_width((unsigned)n))check(db.get(s,i)==db.jump(s,1ULL<<i));
        check(db.get(s,63)==db.jump(s,1ULL<<63));
        for(ll r=-1;r<=n+1;++r){
            ll lo=lower_bound(path.begin(),path.end(),r)-path.begin();
            ll hi=upper_bound(path.begin(),path.end(),r)-path.begin();
            ll k=lo<=h&&path[lo]==r?lo:-1;
            check(db.reachable(s,r)==(k>=0)&&dp.distance(s,r)==k);
            check(db.min_steps(s,r)==(lo<=h?lo:-1)&&db.max_steps(s,r)==hi-1);
            check(db.lower_bound(s,r)==(lo<=h?path[lo]:-1));
            check(db.upper_bound(s,r)==(hi<=h?path[hi]:-1));
            check(db.last_lt(s,r)==(lo?path[lo-1]:-1)&&db.last_le(s,r)==(hi?path[hi-1]:-1));
            check(dp.prod_to(s,r)==(k<0?0:pref[k]));
            check(dp.prod_lt(s,r)==(lo?pref[lo-1]:0)&&dp.prod_le(s,r)==(hi?pref[hi-1]:0));
        }
        for(ll x:{0LL,pref[h]/2,pref[h],pref[h]+1}){
            ll r=upper_bound(pref.begin(),pref.end(),x)-pref.begin()-1;
            ll l=lower_bound(pref.begin(),pref.end(),x)-pref.begin();
            check(dp.max_right(s,[&](ll z){return z<=x;})==r);
            check(dp.min_steps_if(s,[&](ll z){return z>=x;})==(l>h?-1:l));
        }
    }
}

int main(){
    for(int n=0;n<=7;++n){
        vl f(n);
        auto gen=[&](auto&& self,int i,bool right)->void{
            if(i==n){if(right)dag(f);else functional(f);return;}
            for(int j=right?i:0;j<n;++j){
                f[i]=right&&j==i?-1:j;
                self(self,i+1,right);
            }
        };
        if(n<=5)gen(gen,0,false);
        gen(gen,0,true);
    }
    rep(it,1500){
        int n=rng()%65+1;
        vl f(n);
        for(auto& v:f)v=rng()%n;
        functional(f);
        rep(v,n){
            ll t=v+rng()%(n-v);
            f[v]=t==v?-1:t;
        }
        dag(f);
    }
    DoublingFunctionalProd<LL,add_wide,zero_wide> big({0},{1});
    check(big.prod(0,~0ULL)==LL(~0ULL));
    check(big.max_right(0,~0ULL,[](LL){return true;})==~0ULL);
    check(big.min_steps_if(0,~0ULL,[](LL x){return x==LL(~0ULL);})==LL(~0ULL));
    check(big.min_steps_if(0,~0ULL,[](LL){return false;})==-1);
    big.build({1,0},{2,5},0);
    check(big.prod(0,3)==9&&big.jump(0,~0ULL)==1);
    DoublingFunctionalProd<string,join_path,empty_path> s({1,2,0},{"a","b","c"});
    check(s.prod(1,7)=="bcabcab");
    DoublingDagProd<string,join_path,empty_path> t({1,2,3,-1},{"a","b","c","Z"});
    check(t.prod_to(0,3)=="abc"&&t.prod_lt(0,3)=="ab"&&t.prod_le(0,3)=="abc");
    t.build({-1},{"z"});
    check(t.last(0)==0&&t.prod(0,0).empty());
    FunctionalGraph old({0});
    old.build({1,2,0});
    check(old.get_cycle_len(0)==3&&old.rev[0]==vl{2});
    BinaryLifting<LL> oldprod({1,2,0},{2,3,5},0,add_wide);
    check(oldprod.prod(0,4)==12&&oldprod.LOG==64&&oldprod.to[2][0]==1&&oldprod.dat[2][0]==12);
    cout<<"Functional "<<functional_count<<", Dag "<<dag_count<<" passed\n";
}
