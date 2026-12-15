/**
 * Author:
 * Description: Dijsktra algorithm to find shortest path in a graph with positive weights.
 */
#pragma once

vector<ll> dijkstra(vector<vector<pair<ll,ll>>> &adj, ll src){
    ll vertices = adj.size();
    priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<pair<ll,ll>>> pq;
    vector<ll> dist(vertices, LLONG_MAX);
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (const auto &x : adj[u]) {
            ll v = x.first;
            ll weight = x.second;
            if(d>LLONG_MAX-weight) continue;
            if (dist[v] > d + weight) {
                dist[v] = d + weight;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}