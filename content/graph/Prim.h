/**
 * Author:
 * Description: Minimum spanning tree
 * Time: $O(VE)$
 */
#pragma once

ll vertices;
vector<vector<ll>> adj;// LLONG_MAX when no edge
struct Edge {ll w = LLONG_MAX, to = -1;};

void prim() {
    ll total_weight = 0;
    vector<bool> selected(vertices, false);
    vector<Edge> min_e(vertices);
    min_e[0].w = 0;

    for (ll i=0; i<vertices; i++) {
        ll v = -1;
        for (ll j = 0; j < vertices; j++) {
            if (!selected[j] && (v == -1 || min_e[j].w < min_e[v].w)) v = j;
        }

        if (min_e[v].w == LLONG_MAX) {
            cout << "No MST!" << endl;
            return;
        }

        selected[v] = true;
        total_weight += min_e[v].w;
        if (min_e[v].to != -1) cout << v << " " << min_e[v].to << endl;

        for (ll to = 0; to < vertices; to++) {
            if (adj[v][to] < min_e[to].w) min_e[to] = {adj[v][to], v};
        }
    }
}