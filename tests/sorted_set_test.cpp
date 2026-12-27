#include <bits/stdc++.h>
#include "silent-check.hpp"
using namespace std;
using ll=long long;
using pll=pair<ll,ll>;
#include "DataStructureAdvanced/sorted_set.cpp"
static void check(bool ok){if(!ok)abort();}
static_assert(bidirectional_iterator<SortedSet<ll>::iterator>);
static_assert(is_same_v<decltype(*declval<SortedSet<ll>>().begin()),const ll&>);

template<class T,class C>
void equal_to_vector(const SortedSet<T,C>& s,const vector<T>& v){
    check(s.size()==int(v.size()) && s.empty()==v.empty());
    check(s.end()-s.begin()==s.size() && s.nth(s.size())==s.end());
    check(s.to_vector()==v);
    check(equal(v.rbegin(),v.rend(),s.rbegin(),s.rend()));
    if(!v.empty())check(s.front()==v.front() && s.back()==v.back());
    for(int i=0;i<s.size();i+=13){
        check(s.kth(i)==v[i] && s.begin()[i]==v[i]);
        check(s.end()-(s.size()-i)==s.nth(i));
        check(s.lower_bound(v[i])-s.begin()==i);
    }
}

template<class T,class C,class Make>
void differential(C cmp, Make make){
    SortedSet<T,C> s(cmp);
    vector<T> v;
    mt19937 gen(4869);
    auto pick=[&](int n){return int(gen()%n);};
    for(int step=0;step<80000;step++){
        T x=make(pick(10007));
        int n=v.size(),k=pick(n+1);
        auto lb=lower_bound(v.begin(),v.end(),x,cmp);
        int i=lb-v.begin();
        bool exists=i<n && !cmp(x,*lb);
        check(s.count_less(x)==i && s.count_leq(x)==i+int(exists));
        check(s.count_greater(x)==n-i-int(exists)&&s.count_geq(x)==n-i);
        check(s.contains(x)==exists && s.count(x)==int(exists));
        auto [lo,hi]=s.equal_range(x);
        check(lo==s.begin()+i && hi-lo==int(exists));
        check(s.find(x)==(exists?lo:s.end()));
        check(s.partition_point([&](const T& t){return cmp(t,x);})==lo);
        int op=n?pick(13):0;
        if(op<=3){
            if(op<=1) {
                auto [it,ok]=s.insert(x);
                check(ok==!exists && it-s.begin()==i && *it==x);
            } else {
                auto it=s.emplace_hint(s.nth(op==2?i:k),x);
                check(it-s.begin()==i&&*it==x);
            }
            if(!exists)v.insert(lb,x);
        }else if(op==4){
            check(s.erase(x)==int(exists));
            if(exists)v.erase(lb);
        }else if(op<=6){
            k=pick(n);
            if(op==5)check(s.erase_kth(k)==v[k]);
            else check(s.extract(s.begin()+k)==v[k]);
            v.erase(v.begin()+k);
        }else if(op==7 && n>300){
            int r=min(k+pick(4),n);
            auto it=s.erase(s.begin()+k,s.begin()+r);
            v.erase(v.begin()+k,v.begin()+r);
            check(it==s.nth(k));
        }else if(op==8 && n>300){
            k=pick(n);
            auto it=s.erase(s.nth(k));
            v.erase(v.begin()+k);
            check(it==s.nth(k));
        }else if(k<n){
            check(s[k]==v[k] && *(s.begin()+k)==v[k]);
            check(*(s.end()-(n-k))==v[k]);
        }
        check(s.size()==int(v.size()));
        if(step%1024==0)equal_to_vector(s,v);
    }
    equal_to_vector(s,v);
    auto t=s;
    check(t==s);
    s.clear();
    s=move(t);
    check(t.empty());
    equal_to_vector(s,v);
}

struct CompareFirst {
    bool rev;
    bool operator()(const pll& a,const pll& b)const {
        return rev ? a.first>b.first : a.first<b.first;
    }
};
struct ByFirst {
    bool operator()(const pll& a,const pll& b) const {return a.first<b.first;}
};
struct MoveKey {
    int x;
    explicit MoveKey(int v):x(v){}
    MoveKey(MoveKey&&)=default;
    MoveKey& operator=(MoveKey&&)=default;
    bool operator<(const MoveKey& b)const{return x<b.x;}
};

int main(){
    differential<ll>(less<>{},[](int i){return i-5000;});
    differential<pll>(greater<>{},[](int i){return pll(i/11,i%11);});
    differential<string>(less<>{},[](int i){return string(25,'a')+to_string(i);});
    vector<ll> v(250000);
    iota(v.begin(),v.end(),0LL);
    SortedSet a(v);
    equal_to_vector(a,v);
    mt19937 rng(12345);
    for(int t=0;t<5;t++){
        shuffle(v.begin(),v.end(),rng);
        a.clear();
        if(t==1)sort(v.begin(),v.end());
        if(t==2)sort(v.begin(),v.end(),greater<>());
        a.insert_range(v);
        check(a.size()==int(v.size()));
        if(t==3)shuffle(v.begin(),v.end(),rng);
        for(int i=0;i<int(v.size());++i){
            if(t==4){
                int k=int(rng()%a.size());
                auto old=a[k];
                check(a.erase_kth(k)==old);
            }else check(a.erase(v[i])==1);
            if(i%4001==0){
                check(a.size()==int(v.size())-i-1);
                check(is_sorted(a.begin(),a.end()));
                if(!a.empty())check(a.count_less(a[a.size()/2])==a.size()/2);
            }
        }
        check(a.empty()&&a.begin()==a.end());
    }
    sort(v.begin(),v.end());
    a=SortedSet(v.begin(),v.end());
    while(!v.empty()){
        int n=v.size(),l=rng()%n,r=min(n,l+1+int(rng()%3000));
        auto it=a.erase(a.nth(l),a.nth(r));
        v.erase(v.begin()+l,v.begin()+r);
        check(it==a.nth(l));
        if(n<20000||l%8==0)equal_to_vector(a,v);
    }
    SortedSet<pll,CompareFirst> x({{1,1},{3,3}},CompareFirst{false});
    SortedSet<pll,CompareFirst> y({{2,20},{3,30}},CompareFirst{true});
    x.merge(y);
    check(x.size()==3 && x[1]==pll(2,20) && x[2]==pll(3,3));
    check(y.size()==1 && y.front()==pll(3,30));
    SortedSet<pll> z{{1,80},{2,90},{4,7},{4,8}};
    x.merge(z);
    check(z.size()==3&&z.back()==pll(4,8)&&x.back()==pll(4,7));
    SortedSet<ll> b;
    for(int i=0;i<60000;i++){
        if(i%2==0)a.insert(i);
        if(i%3==0)b.insert(i);
    }
    a.merge(b);
    check(a.size()==40000&&b.size()==10000);
    for(ll i=0;i<60000;i++){
        check(a.contains(i)==(i%2==0||i%3==0));
        check(b.contains(i)==(i%6==0));
    }
    b.clear();
    b.insert({2,5});
    a.merge(move(b));
    check(a.size()==40001&&b.size()==1&&b.front()==2);
    a.merge(a);
    check(erase_if(a,[](ll i){return i%2==0;})==30000);
    check(a.size()==10001&&a.contains(5));
    SortedSet<pll,ByFirst> small{{3,-1},{19,-2},{10004,-3}},large;
    for(int i=0;i<10000;i++)large.emplace(i,7*i);
    small.merge(large);
    check(large.size()==2 && large[0]==pll(3,21) && large[1]==pll(19,133));
    check(small.size()==10001 && small[3]==pll(3,-1) && small[19]==pll(19,-2));
    SortedSet<ll> alone;
    alone.merge(a);
    check(a.empty() && alone.size()==10001);
    swap(a,alone);
    check(alone.empty() && a.size()==10001);
    auto it=a.begin();
    while(it!=a.end()) it=a.erase(it);
    check(a.empty());
    vector<int> input{4,4,2,1,2,6};
    SortedSet s(input,greater<>{});
    check(s.to_vector()==vector<int>({6,4,2,1}));
    s.erase_at(2);
    check(s.order_of_key(4)==1&&s.kth(2)==1);
    SortedSet<int> ascending(input.begin(),input.end());
    ascending.merge(s);
    check(s.size()==3&&ascending.size()==4);
    SortedSet<bool> bits{true,true,false};
    check(bits.size()==2&&!bits[0]&&bits[1]);
    SortedSet<MoveKey> m1,m2;
    for(int i=0;i<1000;i++){
        m1.emplace(i);
        m2.emplace(i+500);
    }
    m1.merge(m2);
    check(m1.size()==1500&&m2.size()==500&&m1.erase_kth(8).x==8);
    check(stops_silently([]{SortedSet<int> s; (void)s[0];}));
    check(stops_silently([]{SortedSet<int> s{1}; s.erase(s.end());}));
    check(stops_silently([]{SortedSet<int> s{1}; s.erase(s.end(),s.begin());}));
    check(stops_silently([]{SortedSet<int> s{1},t{2}; s.erase(t.begin());}));
}
