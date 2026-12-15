/**
 * Author:
 * Description: Calculates shortest paths from $s$ in a graph that might have negative edge weights.
 * Unreachable nodes get dist = inf; nodes reachable through negative-weight cycles get dist = -inf.
 * Assumes $V^2 \max |w_i| < \tilde{} 2^{63}$.
 * Time: O(VE)
 */
#pragma once

struct Edge {
    ll source, destination, weight;
};
void bellmanFord(vector<Edge>& graph, ll vertices,ll source) {
    vector<ll> distance(vertices, LLONG_MAX);
    distance[source] = 0;
    for (ll i=0;i<vertices-1; i++) {
        for (const Edge& e : graph) {
            if (distance[e.source] != LLONG_MAX && distance[e.source] + e.weight<distance[e.destination]) {
                distance[e.destination] = distance[e.source] + e.weight;
            }
        }
    }
    for (const Edge& e : graph) {
        if (distance[e.source] != LLONG_MAX && distance[e.source] + e.weight < distance[e.destination]) {
            cout << "Graph contains negative weight cycle\n";
            return;
        }
    }
}