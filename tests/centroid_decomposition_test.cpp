#include <bits/stdc++.h>
#include "silent-check.hpp"
using namespace std;
using ll=long long;
using vl=vector<ll>;
using pll=pair<ll,ll>;
using graph=vector<vl>;
#include "Tree/centroid_decomposition.cpp"
size_t exhaustive_trees=0,random_trees=0,nearest_queries=0;
void require(bool ok){if(!ok)abort();}
graph prufer(int n,size_t code){
    graph g(static_cast<size_t>(n));
    if(n<=1)return g;
    vector<int> sequence(size_t(n-2)),degree(size_t(n),1);
    for(auto&x:sequence){x=int(code%size_t(n));code/=size_t(n);++degree[size_t(x)];}
    for(int x:sequence){
        int leaf=0;while(degree[size_t(leaf)]!=1)++leaf;
        g[size_t(leaf)].push_back(x);g[size_t(x)].push_back(leaf);--degree[size_t(leaf)];--degree[size_t(x)];
    }
    int u=0;while(degree[size_t(u)]!=1)++u;
    int v=u+1;while(degree[size_t(v)]!=1)++v;
    g[size_t(u)].push_back(v);g[size_t(v)].push_back(u);return g;
}
vector<vl> distances(const graph&g){
    const size_t n=g.size();vector<vl> d(n,vl(n,-1));
    for(size_t s=0;s<n;++s){
        vl q{ll(s)};d[s][s]=0;
        for(size_t i=0;i<q.size();++i)for(ll u:g[size_t(q[i])])if(d[s][size_t(u)]<0){
            d[s][size_t(u)]=d[s][size_t(q[i])]+1;q.push_back(u);
        }
    }
    return d;
}
void validate(const graph&g,const CentroidDecomposition&cd,const vector<vl>&d){
    const ll n=ll(g.size());require(cd.size()==n);ll roots=0;
    for(ll v=0;v<n;++v){
        if(cd.parent(v)==-1){++roots;require(cd.depth(v)==0);}
        else{require(cd.parent(v)>=0&&cd.parent(v)<n);require(cd.depth(v)==cd.depth(cd.parent(v))+1);}
        const auto&path=cd.ancestors(v);require(path.size()==size_t(cd.depth(v)+1));
        require(path.size()<=size_t(bit_width(size_t(n))));require((path.back()==pll{v,0}));
        ll above=-1;
        for(auto [c,length]:path){require(c>=0&&c<n);require(cd.parent(c)==above);require(d[size_t(v)][size_t(c)]==length);above=c;}
        vector<char> blocked(size_t(n),false);
        for(ll c=cd.parent(v);c!=-1;c=cd.parent(c))blocked[size_t(c)]=true;
        vl component{v};vector<char> seen=blocked;seen[size_t(v)]=true;
        for(size_t i=0;i<component.size();++i)for(ll u:g[size_t(component[i])])if(!seen[size_t(u)]){seen[size_t(u)]=true;component.push_back(u);}
        seen=blocked;seen[size_t(v)]=true;
        for(ll s:g[size_t(v)])if(!seen[size_t(s)]){
            vl part{s};seen[size_t(s)]=true;
            for(size_t i=0;i<part.size();++i)for(ll u:g[size_t(part[i])])if(!seen[size_t(u)]){seen[size_t(u)]=true;part.push_back(u);}
            require(part.size()<=component.size()/2);
        }
    }
    require(roots==(n==0?0:1));
}
void check(const graph&g,bool queries,mt19937_64&rng){
    const graph original=g;CentroidDecomposition cd(g);require(g==original);
    const auto d=distances(g);validate(g,cd,d);
    if(queries&&!g.empty()){
        const ll n=ll(g.size()),unreached=LLONG_MAX;vl best(size_t(n),unreached);vector<char> active(size_t(n),false);
        for(int t=0;t<150;++t){
            const ll v=ll(rng()%size_t(n));
            if(t>0&&rng()%2){active[size_t(v)]=true;for(auto [c,length]:cd.ancestors(v))best[size_t(c)]=min(best[size_t(c)],length);}
            else{
                ll actual=unreached,expected=unreached;
                for(auto [c,length]:cd.ancestors(v))if(best[size_t(c)]!=unreached)actual=min(actual,best[size_t(c)]+length);
                for(ll u=0;u<n;++u)if(active[size_t(u)])expected=min(expected,d[size_t(v)][size_t(u)]);
                require(actual==expected);++nearest_queries;
            }
        }
    }
}
using WGraph=vector<vector<pll>>;
long long path_checks=0,component_checks=0;
void extended(const graph&g,const vl&w,bool weighted,int seed){
    const int n=int(g.size());
    WGraph wg(n);
    for(int v=0;v<n;++v)for(ll u:g[v])
        wg[v].push_back({u,(max<ll>(u,v)*13+min<ll>(u,v)*5+seed)%19-9});
    CentroidDecomposition cd;
    if(weighted)cd.build_weighted(wg,w);
    else if(seed%2)cd.build(wg,w);
    else cd.build(g,w);
    require(cd.empty()==(n==0)&&cd.size()==n);
    if(!n){require(cd.root()==-1&&cd.order().empty());return;}
    require(cd.parent(cd.root())==-1);
    vl sorted=cd.order();sort(sorted.begin(),sorted.end());
    for(int i=0;i<n;++i)require(sorted[i]==i);
    for(int c=0;c<n;++c){
        const auto [l,r]=cd.range(c);
        require(0<=l&&l<r&&r<=n&&cd.order()[l]==c);
        const auto nodes=cd.vertices(c);
        require(nodes.data()==cd.order().data()+l&&ll(nodes.size())==r-l&&cd.component_size(c)==r-l);
        vector<int> part(n,-2);
        for(ll x=cd.parent(c);x!=-1;x=cd.parent(x))part[x]=-3;
        part[c]=-1;
        vector<vl> groups;
        for(ll s:g[c])if(part[s]==-2){
            part[s]=int(groups.size());
            vl q{s};
            for(size_t i=0;i<q.size();++i)for(ll v:g[q[i]])if(part[v]==-2){
                part[v]=part[s];q.push_back(v);
            }
            groups.push_back(q);
        }
        ll mass=w.empty()?1:w[c],cnt=1;
        for(const auto&group:groups)for(ll x:group){mass+=w.empty()?1:w[x];++cnt;}
        require(cd.component_weight(c)==mass&&cd.component_size(c)==cnt);
        require(cd.children(c).size()==groups.size()&&cd.branch(c,c)==-1);
        ll next=l+1;
        for(ll child:cd.children(c)){
            require(cd.parent(child)==c&&cd.range(child).first==next);
            next=cd.range(child).second;
            require(part[child]>=0);
            const auto&group=groups[part[child]];
            require(cd.component_size(child)==ll(group.size()));
            ll sub=0;
            for(ll x:group){
                require(cd.branch(c,x)==child&&cd.is_ancestor(child,x));
                sub+=w.empty()?1:w[x];
            }
            require(sub==cd.component_weight(child)&&sub<=mass/2);
            if(!mass)require(ll(group.size())<=cnt/2);
        }
        require(next==r);
        for(int v=0;v<n;++v){
            require(cd.is_ancestor(c,v)==(part[v]>=-1));
            if(part[v]<-1)require(cd.branch(c,v)==-1);
        }
        ++component_checks;
    }
    for(int u=0;u<n;++u){
        vl q{u},par(n,-1),d(n);par[u]=u;
        for(size_t i=0;i<q.size();++i)for(auto [v,cost]:wg[q[i]])if(par[v]==-1){
            par[v]=q[i];d[v]=d[q[i]]+(weighted?cost:1);q.push_back(v);
        }
        const auto&a=cd.ancestors(u);
        size_t t=0;
        cd.for_each_ancestor(u,[&](ll c,ll len,ll child){
            require(t<a.size()&&a[t]==pll(c,len)&&cd.depth(c)==ll(t));
            require(d[c]==len&&cd.ancestor_dist(c,u)==len&&cd.branch(c,u)==child);
            require(child==(t+1<a.size()?a[t+1].first:-1));++t;
        });
        require(t==a.size()&&a.front().first==cd.root()&&a.back()==pll(u,0));
        vector<char> seen(n);
        for(ll c=u;c!=-1;c=cd.parent(c))seen[c]=true;
        for(int v=0;v<n;++v){
            ll c=v;while(!seen[c])c=cd.parent(c);
            require(cd.lca(u,v)==c&&cd.dist(u,v)==d[v]);
            ll x=v;while(x!=u&&x!=c)x=par[x];require(x==c);
            ++path_checks;
        }
    }
}
void extra_cases(){
    extended({}, {},true,0);
    mt19937_64 rng(719618);
    for(int t=0;t<250;++t){
        int n=1+int(rng()%70);
        graph g(n);vl w(n);
        for(int i=1;i<n;++i){
            int p=int(rng()%i);g[p].push_back(i);g[i].push_back(p);
        }
        for(auto&row:g)shuffle(row.begin(),row.end(),rng);
        for(ll&x:w)x=t%7==0?0:ll(rng()%23);
        extended(g,{},true,t);extended(g,w,true,t);extended(g,w,false,t);
    }
    graph line(64);vl w(64);
    for(int i=1;i<64;++i){
        line[i-1].push_back(i);line[i].push_back(i-1);
        w[i]=1LL<<(i-1);
    }
    extended(line,w,true,0);
    CentroidDecomposition cd(line,w);
    require(cd.component_weight(cd.root())==LLONG_MAX&&cd.depth(0)==63);
    WGraph edge={{{1,LLONG_MIN}},{{0,LLONG_MIN}}};
    cd.build_weighted(edge);require(cd.dist(0,1)==LLONG_MIN);
    cd.build(edge);require(cd.dist(0,1)==1&&cd.component_weight(cd.root())==2);
    cd.build_weighted({});require(cd.empty()&&cd.root()==-1);
    graph g={{1},{0,2},{1}};
    cd.build(g);
    require(stops_silently([&]{cd.build(g,{1});}));
    require(stops_silently([&]{cd.build(g,{1,-1,3});}));
    require(stops_silently([&]{cd.build(g,{LLONG_MAX,1,0});}));
    require(stops_silently([&]{cd.build_weighted({{{1,3}},{{0,4}}});}));
    require(stops_silently([&]{cd.build_weighted({{{1,LLONG_MAX}},{{0,LLONG_MAX},{2,1}},{{1,1}}});(void)cd.dist(0,2);}));
    require(stops_silently([&]{(void)cd.ancestor_dist(0,2);}));
    require(stops_silently([&]{(void)cd.children(-1);}));
    require(stops_silently([&]{(void)cd.vertices(3);}));
    require(stops_silently([&]{(void)cd.lca(0,3);}));
    cout<<"Centroid extensions: "<<path_checks<<" pair distances and LCAs, "<<component_checks<<" component checks, weighted edges and vertex masses, 9 silent-stop cases\n";
}
int main(){
    extra_cases();
    mt19937_64 rng(4869);CentroidDecomposition empty;require(empty.size()==0);check({},false,rng);
    for(int n=1;n<=7;++n){
        size_t count=1;for(int i=0;i<n-2;++i)count*=size_t(n);
        for(size_t code=0;code<count;++code){auto tree=prufer(n,code);check(tree,false,rng);
            extended(tree,{},false,int(code));
            ++exhaustive_trees;}
    }
    for(int t=0;t<500;++t){
        const int n=1+int(rng()%80);graph g(static_cast<size_t>(n));
        for(int v=1;v<n;++v){const ll p=ll(rng()%size_t(v));g[size_t(v)].push_back(p);g[size_t(p)].push_back(v);}
        for(auto&row:g)shuffle(row.begin(),row.end(),rng);
        check(g,true,rng);++random_trees;
    }
    graph g={{1},{0,2,3},{1},{1,4},{3}};CentroidDecomposition cd(g);auto saved=cd.ancestors(4);g.clear();
    require(cd.size()==5&&saved.back()==pll(4,0));
    cd.build(graph{{}});require(cd.size()==1&&cd.parent(0)==-1&&cd.ancestors(0)==vector<pll>({{0,0}}));
    cd.build({});require(cd.size()==0&&saved.back()==pll(4,0));
    const vector<graph> invalid={{{0}},{{1},{}},{{1},{0,2},{1,0}},{{1,2},{2},{1}},{{1,2},{0,2},{0,1},{}},{{1,1},{0,0},{3},{2}},{{-1}},{{2},{0}}};
    for(const auto&bad:invalid)require(stops_silently([&]{CentroidDecomposition rejected(bad);}));
    for(int api=0;api<3;++api)for(ll v:{-1LL,1LL})require(stops_silently([&]{
        CentroidDecomposition one(graph{{}});if(api==0)(void)one.parent(v);if(api==1)(void)one.depth(v);if(api==2)(void)one.ancestors(v);
    }));
    require(stops_silently([&]{(void)empty.ancestors(0);}));
    const ll n=200000;
    for(int shape=0;shape<2;++shape){
        graph large(static_cast<size_t>(n));
        for(ll v=1;v<n;++v){ll p=shape==0?v-1:0;large[size_t(v)].push_back(p);large[size_t(p)].push_back(v);}
        CentroidDecomposition decomposition(large);require(decomposition.size()==n);
        require(decomposition.dist(1,n-1)==(shape==0?n-2:2));
        require(decomposition.vertices(decomposition.root()).size()==size_t(n));
        for(ll v=0;v<n;++v){
            const auto&path=decomposition.ancestors(v);require(path.size()==size_t(decomposition.depth(v)+1));require(path.size()<=size_t(bit_width(size_t(n))));
            ll above=-1;
            for(auto [c,length]:path){require(decomposition.parent(c)==above);require(length==(shape==0?abs(c-v):(c==v?0:(c==0||v==0?1:2))));above=c;}
            require((path.back()==pll{v,0}));
        }
        if(shape==1)for(ll v=1;v<n;++v)require(decomposition.parent(v)==0&&decomposition.depth(v)==1);
    }
    cout<<"Passed "<<exhaustive_trees<<" exhaustive labelled trees, "<<random_trees<<" random trees, "<<nearest_queries
        <<" nearest-marked comparisons; 200000-node path/star, rebuild, 15 silent-stop cases\n";
}
