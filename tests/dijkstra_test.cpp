void dijkstra_test_require(bool condition){
    if(!condition) abort();
}

void dijkstra_test_compare(const graph& g,const Graph& wg,const vl& starts){
    ll n=g.size();
    vector<vl> a(n,vl(n,dijkstra_inf)),b(n,vl(n,dijkstra_inf));
    for(ll i=0;i<n;i++){
        a[i][i]=b[i][i]=0;
        for(ll to:g[i]) a[i][to]=min(a[i][to],1LL);
        for(auto [to,w]:wg[i]) b[i][to]=min(b[i][to],w);
    }
    for(auto* matrix:{&a,&b}) for(ll k=0;k<n;k++) for(ll i=0;i<n;i++) for(ll j=0;j<n;j++){
        LL sum=(LL)(*matrix)[i][k]+(*matrix)[k][j];
        if(sum<(*matrix)[i][j]) (*matrix)[i][j]=(ll)sum;
    }
    vl expected(n,dijkstra_inf),weighted(n,dijkstra_inf);
    for(ll s:starts) for(ll i=0;i<n;i++){
        expected[i]=min(expected[i],a[s][i]);
        weighted[i]=min(weighted[i],b[s][i]);
    }
    const graph saved_g=g;
    const Graph saved_wg=wg;
    dijkstra_test_require(dijkstra(g,starts)==expected);
    dijkstra_test_require(dijkstra(wg,starts)==weighted);
    dijkstra_test_require(g==saved_g && wg==saved_wg);
    if(starts.size()==1){
        ll s=starts[0];
        dijkstra_test_require(dijkstra(g,s)==expected);
        dijkstra_test_require(dijkstra(wg,s)==weighted);
        dijkstra_test_require(dijkstra(g,{s})==expected);
        dijkstra_test_require(dijkstra(wg,{s})==weighted);
    }
    if(starts.size()==2){
        dijkstra_test_require(dijkstra(g,{starts[0],starts[1]})==expected);
        dijkstra_test_require(dijkstra(wg,{starts[0],starts[1]})==weighted);
    }
    if(starts.empty()){
        dijkstra_test_require(dijkstra(g,{})==expected);
        dijkstra_test_require(dijkstra(wg,{})==weighted);
    }
}

void dijkstra_test_initial(const graph& g,const Graph& wg,const vl& initial){
    const ll n=g.size(),cap=dijkstra_inf;
    vl a=initial,b=initial;
    for(ll& x:a) x=min(x,cap);
    b=a;
    for(ll pass=1;pass<n;pass++){
        vl aa=a,bb=b;
        for(ll v=0;v<n;v++){
            if(a[v]<cap) for(ll to:g[v]) aa[to]=min(aa[to],a[v]+1);
            if(b[v]<cap) for(auto [to,w]:wg[v]){
                LL sum=LL(b[v])+w;
                if(sum<bb[to]) bb[to]=(ll)sum;
            }
        }
        a.swap(aa);
        b.swap(bb);
    }
    vl input=initial;
    dijkstra_test_require(dijkstra_dist(g,input)==a && input==initial);
    dijkstra_test_require(dijkstra_dist(wg,input)==b && input==initial);
    dijkstra_test_require(dijkstra_dist(wg,move(input))==b);
}

void dijkstra_test_all(){
    static_assert(dijkstra_inf==3000000000000000000LL && inf==LLONG_MAX);
    static_assert(is_same_v<decltype(dijkstra_dist(declval<const graph&>(),vl{})),vl>);
    static_assert(is_same_v<decltype(dijkstra_dist(declval<const Graph&>(),vl{})),vl>);
    dijkstra_test_initial(graph{},Graph{},{});
    dijkstra_test_initial(graph(1),Graph(1),{LLONG_MIN});
    dijkstra_test_initial({{1},{2},{},{}},{{{1,5},{2,20}},{{2,7}},{},{}},{10,3,dijkstra_inf,dijkstra_inf});
    dijkstra_test_initial({{1},{2},{},{}},{{{1,5}},{{2,7}},{},{}},{inf,dijkstra_inf,dijkstra_inf,inf});
    dijkstra_test_initial({{2},{0},{3},{}},{{{2,4}},{{0,2}},{{3,1}},{}},{50,-5,9,dijkstra_inf});
    dijkstra_test_initial({{1},{2},{3},{}},{{{1,LLONG_MAX}},{{2,dijkstra_inf}},{{3,LLONG_MAX}},{}},{LLONG_MIN,inf,inf,inf});
    dijkstra_test_initial({{1},{2},{3},{}},{{{1,1}},{{2,1}},{{3,0}},{}},{dijkstra_inf-2,inf,inf,inf});
    dijkstra_test_require(dijkstra_dist(Graph{{{1,LLONG_MAX}},{}},vl{1,inf})==vl({1,dijkstra_inf}));
    dijkstra_test_require(Pow2.size()==61);
    for(size_t i=0;i<61;i++) dijkstra_test_require(Pow2[i]==(1LL<<i));
    dijkstra_test_require(Pow2[60]==1152921504606846976LL);
    static_assert(is_same_v<decltype(dijkstra(declval<const graph&>(),0LL)),vl>);
    static_assert(is_same_v<decltype(dijkstra(declval<const Graph&>(),declval<const vl&>())),vl>);
    dijkstra_test_compare(graph{},Graph{},{});
    dijkstra_test_compare(graph(1),Graph(1),{});
    dijkstra_test_compare(graph(1),Graph(1),{0});
    dijkstra_test_compare(graph(1),Graph(1),{0,0,0});
    graph g={{0,1,1},{0,1,2},{3},{2},{}};
    Graph wg={{{0,0},{1,10},{1,1}},{{0,0},{1,0},{2,0}},{{3,0}},{{2,0}},{}};
    for(vl starts:{vl{},vl{0},vl{1},vl{0,2},vl{0,0},vl{4},vl{0,1,2,3,4}})
        dijkstra_test_compare(g,wg,starts);
    graph overflow_g={{1,2,3},{2,3},{3},{4},{}};
    Graph overflow_wg={{{1,dijkstra_inf-2},{2,dijkstra_inf},{3,dijkstra_inf-1}},{{2,1},{3,10}},{{3,0}},{{4,1}},{}};
    dijkstra_test_compare(overflow_g,overflow_wg,{0});
    dijkstra_test_require(dijkstra(overflow_wg,0)==vl({0,dijkstra_inf-2,dijkstra_inf-1,dijkstra_inf-1,dijkstra_inf}));
    dijkstra_test_require(dijkstra(overflow_wg,{0,4})==vl({0,dijkstra_inf-2,dijkstra_inf-1,dijkstra_inf-1,0}));
    mt19937_64 random(20261025),initial_rng(20261220);
    for(int test=0;test<3000;test++){
        ll n=1+random()%10;
        graph rg(n);
        Graph rwg(n);
        bool undirected=random()%2;
        int edges=random()%101;
        for(int edge=0;edge<edges;edge++){
            ll v=random()%n,to=random()%n;
            ll w=random()%31;
            if(test%4==0){
                switch(random()%5){
                    case 0:w=dijkstra_inf;break;
                    case 1:w=dijkstra_inf-1-random()%100;break;
                    case 2:w=dijkstra_inf/2+random()%100;break;
                }
            }
            rg[v].push_back(to);
            rwg[v].push_back({to,w});
            if(undirected){rg[to].push_back(v);rwg[to].push_back({v,w});}
        }
        vl starts;
        ll count=random()%(2*n+1);
        for(ll i=0;i<count;i++) starts.push_back(random()%n);
        vl initial(n);
        for(ll& x:initial){
            switch(initial_rng()%8){
                case 0:x=dijkstra_inf;break;
                case 1:x=LLONG_MIN+(ll)(initial_rng()%101);break;
                case 2:x=dijkstra_inf-1-(ll)(initial_rng()%101);break;
                case 3:x=LLONG_MAX;break;
                default:x=(ll)(initial_rng()%201)-100;
            }
        }
        dijkstra_test_initial(rg,rwg,initial);
        dijkstra_test_compare(rg,rwg,starts);
        dijkstra_test_compare(rg,rwg,{(ll)(random()%n)});
    }
    const ll n=200000;
    graph chain(n);
    Graph weighted_chain(n);
    for(ll i=0;i+1<n;i++){
        chain[i].push_back(i+1);
        weighted_chain[i].push_back({i+1,1000000000LL});
    }
    auto unweighted=dijkstra(chain,0);
    auto weighted=dijkstra(weighted_chain,0);
    for(ll i=0;i<n;i++){
        dijkstra_test_require(unweighted[i]==i);
        dijkstra_test_require(weighted[i]==i*1000000000LL);
    }
    vl initial(n,dijkstra_inf);
    initial[0]=0;
    dijkstra_test_require(dijkstra_dist(chain,initial)==unweighted);
    dijkstra_test_require(dijkstra_dist(weighted_chain,initial)==weighted);
    for(ll i=0;i<n;i++) initial[i]=n-i;
    dijkstra_test_require(dijkstra_dist(chain,initial)==initial);
    dijkstra_test_require(dijkstra_dist(weighted_chain,initial)==initial);
    vl repeated(n,0);
    dijkstra_test_require(dijkstra(chain,repeated)==unweighted);
    dijkstra_test_require(dijkstra(weighted_chain,repeated)==weighted);
    Graph parallel(2);
    for(ll w=n;w>=0;w--) parallel[0].push_back({1,w});
    dijkstra_test_require(dijkstra(parallel,0)==vl({0,0}));
    cout<<"Dijkstra passed: 3000 randomized graphs (Floyd-Warshall and initial-distance Bellman-Ford), boundary cases, 200000-vertex chain and parallel edges; all 61 Pow2 values passed.\n";
}
