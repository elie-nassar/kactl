/**
 * Author:
 * Description: Determine if a graph is bipartite.
 */
#pragma once

bool isBipartite(ll vertices,vector<vector<ll>>& adj) {
    vector<ll> side(vertices, -1);
    bool is_bipartite = true;
    queue<ll> q;
    for (ll st = 0; st < vertices; st++) {
        if (side[st] == -1) {
            q.push(st);
            side[st] = 0;
            while (!q.empty()) {
                ll v = q.front();
                q.pop();
                for (ll u : adj[v]) {
                    if (side[u] == -1) {
                        side[u] = side[v] ^ 1;
                        q.push(u);
                    } else {
                        is_bipartite &= side[u] != side[v];
                    }
                }
            }
        }
    }

    return is_bipartite;
}