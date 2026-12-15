//Sum Dynamic Weighted Tree Distance 

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<pair<int, int>> g[N];

long long dfs(int src, int tar){
    vector<int> par(N, -1);
    vector<long long> dist(N, 0);

    stack<int> st;
    st.push(src);
    par[src] = src;//marking as visited

    while(!st.empty()){
        int u = st.top(); st.pop();

        if(u == tar) return dist[u];

        for(auto &t : g[u]){
            int v = t.first;
            int w = t.second;

            if(par[v] != -1) continue;

            par[v] = u;
            dist[v] = dist[u] + w;
            st.push(v);
        }
    }

    return -1;
}



//queries type 1 : update the weight
//type 2 call dfs and update the ans
long long sumtreedis(int n, vector<vector<int>> &edges, vector<vector<int>>&queries ){
    //build the graph

    for(auto &e : edges){
        //undir graph
        int u = e[0], v = e[1], w = e[2];
        g[e[0]].push_back({e[1], e[2]});
        g[e[1]].push_back({e[0], e[2]});

    }

    long long ans = 0;

    
    for(auto &q : queries){
        int type = q[0];
        int u = q[1], v = q[2];

        if(type == 1){
            int newW = q[3];

            for(auto &n : g[u]){
                if(n.first == v) n.second = newW;// update the weight   u -> v
            }

            for(auto &n : g[v]){
                if(n.first == u) n.second = newW;// v ->
            }
        }else{//type 2
            ans += dfs(u, v);
        }
    }

    return ans;
    
}

int main() {
    int n;
    cin >> n;

    vector<vector<int>> edges;

    // Read n-1 edges
    for (int i = 0; i < n - 1; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    int q;
    cin >> q;

    vector<vector<int>> queries;

    // Read queries
    for (int i = 0; i < q; i++) {
        int type, u, v;
        cin >> type >> u >> v;

        if (type == 1) {
            int w;
            cin >> w;
            queries.push_back({type, u, v, w});
        }
        else {
            queries.push_back({type, u, v});
        }
    }

    // Pass input to your function
    cout << sumtreedis(n, edges, queries) << endl;

    return 0;
}