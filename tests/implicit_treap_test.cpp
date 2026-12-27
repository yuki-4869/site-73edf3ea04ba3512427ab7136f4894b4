#include <bits/stdc++.h>
#include "silent-check.hpp"
using namespace std;
using ll=long long;
using vl=vector<ll>;
#include "DataStructureAdvanced/implicit_treap.cpp"

static void check(bool ok){if(!ok)abort();}
static ll sum_of(const vl& v,int l,int r){return accumulate(v.begin()+l,v.begin()+r,0LL);}
static void verify(const ImplicitTreap& t,const vl& v){
    check(t.size()==int(v.size())&&t.empty()==v.empty());
    check(t.total_sum()==sum_of(v,0,v.size()) && t.to_vector()==v);
    if(!v.empty())check(t.front()==v.front()&&t.back()==v.back());
}
using Treap=ImplicitTreap;
static_assert(bidirectional_iterator<Treap::iterator>);
static_assert(bidirectional_iterator<Treap::const_iterator>);
static_assert(sized_sentinel_for<Treap::const_iterator,Treap::iterator>);
static_assert(permutable<Treap::iterator>);
static_assert(!indirectly_writable<Treap::const_iterator,ll>);
static_assert(ranges::bidirectional_range<const Treap>);

static void check_walk(Treap& tr,const vl& v){
    const auto& t=tr;
    check(tr.end()-tr.cbegin()==int(v.size()) && tr.cend()-tr.begin()==int(v.size()));
    check(tr.begin()==t.begin() && tr.end()==t.end());
    check(tr.total_sum()==accumulate(v.begin(),v.end(),0LL));
    check(vl(t.rbegin(),t.rend())==vl(v.rbegin(),v.rend()));
    check(vl(tr.begin(),tr.end())==v && ranges::equal(t,v));
    check(accumulate(tr.begin(),tr.end(),0LL)==tr.total_sum());
    auto left=tr.begin(),right=tr.end();
    for(int i=0;i<tr.size();i++){
        --right;
        check(ll(*left)==v[i] && ll(*right)==v[v.size()-i-1]);
        check(left-tr.begin()==i && tr.cend()-right==i+1);
        check(left[-i]==v.front() && right[i]==v.back());
        ++left;
    }
    check(left==tr.end() && right==tr.begin());
}
static void iterators(){
    Treap t{1,2,3,4};
    auto i=t.begin()+1;
    auto j=t.cbegin()+2;
    check(*i==2 && *j==3);
    t.range_add(t.cbegin(),t.end(),7);
    check(*i==9&&*j==10&&j-i==1);
    *i=*j;
    check(t.range_sum(i,t.cend())==31);
    auto x=*i;
    *i=50;
    check(x==50 && t.total_sum()==79);
    t.front()=-1;t.back()+=2;
    istringstream in("12 10");
    in>>t.at(0)>>*i;
    ++*i;
    check(t[1]++==11);
    t[1]*=2;t[1]-=1;
    check_walk(t,{12,23,10,13});
    swap(t[1],t.front());
    iter_swap(t.begin()+2,t.end()-1);
    check_walk(t,{23,12,13,10});
    ranges::reverse(t);
    check_walk(t,{10,13,12,23});
    auto p1=t.insert(t.cbegin()+1,{6,7,8});
    check(*p1==6 && p1==1+t.begin());
    check(t.erase(p1,p1+3)==t.begin()+1);
    t.append_range(t);
    check_walk(t,{10,13,12,23,10,13,12,23});
    t.assign(t.begin()+1,t.end()-2);
    check_walk(t,{13,12,23,10,13});
    t.prepend_range(views::iota(1,4));
    t.assign_range(t|views::reverse);
    check_walk(t,{13,10,23,12,13,3,2,1});
    t.assign({1,2,3,4});
    t.insert(t.end(),2,9);
    auto inserted=t.emplace(t.cend(),7);
    check(inserted==t.end()-1);
    t.emplace_front()=11;t.emplace_back(3)+=2;
    check_walk(t,{11,1,2,3,4,9,9,7,5});
    t.splice(t.begin(),t,t.begin()+2,t.begin()+5);
    check_walk(t,{2,3,4,11,1,9,9,7,5});
    t.splice(t.end(),t,t.begin(),t.begin()+3);
    check_walk(t,{11,1,9,9,7,5,2,3,4});
    t.splice(t.begin()+3,t,t.begin()+1,t.begin()+5);
    check_walk(t,{11,1,9,9,7,5,2,3,4});
    Treap another(3,12);
    another.splice(another.begin()+1,t,t.begin()+4);
    check_walk(another,{12,7,12,12});
    t.splice(t.end(),another);
    check(another.empty());
    check_walk(t,{11,1,9,9,5,2,3,4,12,7,12,12});
    check(erase(t,12)==3);
    check(erase_if(t,[](ll a){return a%2==0;})==2);
    t.sort(greater<>());
    check_walk(t,{11,9,9,7,5,3,1});
    t.reverse();t.resize(3);
    check_walk(t,{1,3,5});
    t.resize(5,9);
    check_walk(t,{1,3,5,9,9});
    for(auto&& z:t)z+=1;
    for(auto it=t.begin();it!=t.end();){
        if(*it==10)it=t.erase(it);
        else ++it;
    }
    check_walk(t,{2,4,6});
    auto [a,b]=t.split(t.cbegin()+1);
    check(t.empty() && a==Treap{2} && b==Treap({4,6}));
    auto mid=b.extract_range(b.begin(),b.end());
    a.insert(a.cbegin(),move(mid));
    check_walk(a,{4,6,2});
    check(a.extract(a.begin())==4);
    swap(a,b);check_walk(b,{6,2});
    copy(b.begin(),b.end(),back_inserter(a));
    copy(b.rbegin(),b.rend(),inserter(a,a.begin()+1));
    check_walk(a,{6,2,6,2});
    check(ranges::find(a,2LL)==a.begin()+1);
    fill(a.begin(),a.end(),0LL);
    iota(a.begin(),a.end(),1LL);
    check_walk(a,{1,2,3,4});
    check(stops_silently([]{Treap a{1},b{2};a.erase(b.begin());}));
    check(stops_silently([]{Treap a{1};a.erase(a.end());}));
    check(stops_silently([]{Treap a{1};a.erase(a.end(),a.begin());}));
    check(stops_silently([]{Treap a;--a.begin();}));
    check(stops_silently([]{Treap a;static_cast<void>(*a.end());}));
    check(stops_silently([]{Treap a;a.resize(-1);}));
}
static void random_edits(){
    mt19937 gen(4869);
    Treap tr;
    vl v;
    auto pick=[&](int n){return int(gen()%n);};
    for(int step=0;step<100000;++step){
        int n=tr.size(),l=pick(n+1),r=pick(n+1),k=pick(n+1);
        if(l>r)swap(l,r);
        ll x=pick(401)-200;
        auto a=tr.begin()+l,b=tr.begin()+r;
        auto c=tr.cbegin()+k;
        int op=n==0?0:pick(14);
        if(n>350)op=1;
        switch(op){
            case 0:{
                int cnt=pick(11);
                auto it=tr.insert(c,cnt,x);
                v.insert(v.begin()+k,cnt,x);
                check(it-tr.cbegin()==k);
                break;
            }
            case 1:{
                auto it=tr.erase(a,b);
                v.erase(v.begin()+l,v.begin()+r);
                check(it==tr.begin()+l);
                if(l<tr.size())check(*it==v[l]);
                break;
            }
            case 2:tr.range_add(a,b,x);for(int q=l;q<r;q++)v[q]+=x;break;
            case 3:tr.range_reverse(a,b);reverse(v.begin()+l,v.begin()+r);break;
            case 4:{
                tr.splice(c,tr,a,b);
                if(k<l)rotate(v.begin()+k,v.begin()+l,v.begin()+r);
                else if(k>r)rotate(v.begin()+l,v.begin()+r,v.begin()+k);
                break;
            }
            case 5:if(l<n){*a+=x;v[l]+=x;}break;
            case 6:if(l<n&&k<n){tr[k]=tr[l];v[k]=v[l];}break;
            case 7:if(l<n&&r<n){iter_swap(a,b);swap(v[l],v[r]);}break;
            case 8:check(tr.range_sum(a,b)==sum_of(v,l,r));break;
            case 9:tr.resize(k+10,x);v.resize(k+10,x);break;
            case 10:tr.reverse();reverse(v.begin(),v.end());break;
            case 11:{
                vl mid(v.begin()+l,v.begin()+r);
                tr.insert(c,a,b);
                v.insert(v.begin()+k,mid.begin(),mid.end());
                break;
            }
            case 12:if(k<n){check(*c==v[k]);tr.range_add(0,n,x);for(ll& y:v)y+=x;check(*c==v[k]);}break;
            case 13:if(l<n){auto it=tr.erase(a);v.erase(v.begin()+l);check(it==tr.begin()+l);}break;
        }
        check(int(v.size())==tr.size() && tr.total_sum()==sum_of(v,0,v.size()));
        if(step%43==0)check_walk(tr,v);
    }
    check_walk(tr,v);
}
int main(){
    iterators();
    random_edits();
    mt19937_64 rng(2087);
    auto pick=[&](int n){return int(rng()%n);};
    ImplicitTreap t;
    vl v;
    for(int length:{0,1,2,7,100,1024}){
        v.resize(length);
        iota(v.begin(),v.end(),-length);
        t.build(v);
        t.range_add(0,length,25);
        for(auto& x:v)x+=25;
        t.range_reverse(0,length);
        reverse(v.begin(),v.end());
        for(int k=0;k<=length;k++){
            auto [a,b]=t.split(k);
            check(t.empty());
            verify(a,vl(v.begin(),v.begin()+k));
            verify(b,vl(v.begin()+k,v.end()));
            a.merge_with(move(b));
            check(b.empty());
            t=move(a);
            check(a.empty());
        }
        auto [x,y]=t.split(t.root,length/2);
        t.root=t.merge(x,y);
        verify(t,v);
    }
    for(int step=0;step<150000;step++){
        int n=t.size(),i=pick(n+1),j=pick(n+1),k=pick(max(n,1));
        if(i>j)swap(i,j);
        ll d=pick(2001)-1000;
        switch(n?pick(18):0){
            case 0:t.insert(i,d);v.insert(v.begin()+i,d);break;
            case 1:t.push_back(d);v.push_back(d);break;
            case 2:t.push_front(d);v.insert(v.begin(),d);break;
            case 3:t.erase(k);v.erase(v.begin()+k);break;
            case 4:check(t.extract(k)==v[k]);v.erase(v.begin()+k);break;
            case 5:check(t[k]==v[k]);t.set_val(k,d);v[k]=d;break;
            case 6:case 7:t.range_add(i,j,d);for(int a=i;a<j;a++)v[a]+=d;break;
            case 8:case 9:t.range_reverse(i,j);reverse(v.begin()+i,v.begin()+j);break;
            case 10:check(t.range_sum(i,j)==sum_of(v,i,j));break;
            case 11:{
                auto u=t.extract_range(i,j);
                vl part(v.begin()+i,v.begin()+j);
                v.erase(v.begin()+i,v.begin()+j);
                int q=pick(t.size()+1);
                t.insert(q,move(u));v.insert(v.begin()+q,part.begin(),part.end());
                check(u.empty());break;
            }
            case 12:{
                auto [a,b]=t.split_at(j);
                rotate(v.begin(),v.begin()+j,v.end());
                b.join(a);t=move(b);
                check(a.empty()&&b.empty());break;
            }
            case 13:{
                ImplicitTreap u=t;
                u.range_add(0,n,1);
                check(u.total_sum()==t.total_sum()+n);
                u=t;u.clear();check(u.empty());break;
            }
            case 14:
                if(n>150){t.erase_range(i,j);v.erase(v.begin()+i,v.begin()+j);}
                else {t.join(t);t.insert(i,move(t));}
                break;
            case 15:if(n>50){check(t.pop_front()==v.front());v.erase(v.begin());}break;
            case 16:if(n>50){check(t.pop_back()==v.back());v.pop_back();}break;
            case 17:t.insert(j,ImplicitTreap(vl{d,-d}));v.insert(v.begin()+j,{d,-d});break;
        }
        check(t.size()==int(v.size())&&t.total_sum()==sum_of(v,0,v.size()));
        if(step%47==0)verify(t,v);
    }
    verify(t,v);
    t.build(vl(300000,1));
    for(int step=0;step<100000;++step){
        t.range_reverse(0,t.size());
        t.range_add(0,t.size(),1);
        check(t.extract(150000)==step+2);
        t.insert(150000,step+2);
    }
    check(t.total_sum()==300000LL*100001);
    t.build({});
    check(t.empty());
    check(stops_silently([]{ImplicitTreap().get(0);}));
    check(stops_silently([]{ImplicitTreap().insert(1,3);}));
    check(stops_silently([]{ImplicitTreap().split_at(-1);}));
    check(stops_silently([]{ImplicitTreap(vl{1,2}).range_reverse(2,1);}));
}
