/**
 * Author:
 * Description: Minimum spanning tree
 * Time: $O(|E|log(|E|) + |V|^2)$
 */
#pragma once

struct Edge {
    ll a, b, weight;
    bool operator <(const Edge& other ) const {
        return weight<other.weight;
    }
};
int kruskal(int V, vector<Edge> &edges) {
    sort(edges.begin(), edges.end());
    UF uf(V);
    int cost = 0, count = 0;
    for (auto &e : edges) {
        int x = e.a, y = e.b, w = e.weight;        
        if (uf.find(x) != uf.find(y)) {
            uf.join(x, y);
            cost += w;
            if (++count == V - 1) break;
        }
    }
    return cost;
}