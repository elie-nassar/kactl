/**
 * Author:
 * Description: Shortest path with heuristic (admissible h; consistent avoids re-expansions)
 * Time: O((V + E) log V) worst-case
 */
#pragma once

struct AStar {
	const ll INF = LLONG_MAX;

	struct Edge {
		int to;
		ll w;
	};

	struct Node {
		ll f, g;
		int u;
		bool operator>(const Node& o) const {
			return f != o.f ? f > o.f : g < o.g;
		}
	};

	int n, timer = 0;
	vector<vector<Edge>> adj;
	vector<ll> dist;
	vector<int> seen, parent;
	priority_queue<Node, vector<Node>, greater<Node>> pq;

	AStar(int n) : n(n), adj(n), dist(n), seen(n, 0), parent(n, -1) {}

	void addEdge(int u, int v, ll w) { adj[u].push_back({v, w}); }

	template <class H>
	ll solve(int s, int t, H&& h) {
		++timer;
		pq = decltype(pq)();
		dist[s] = 0;
		seen[s] = timer;
		parent[s] = -1;
		pq.push({h(s), 0, s});

		while (!pq.empty()) {
			auto [f, g, u] = pq.top();
			pq.pop();
			if (g != dist[u]) continue;
			if (u == t) return g;
			for (const auto& [v, w] : adj[u]) {
				ll ng = g + w;
				if (seen[v] != timer || ng < dist[v]) {
					seen[v] = timer;
					dist[v] = ng;
					parent[v] = u;
					pq.push({ng + h(v), ng, v});
				}
			}
		}
		return INF;
	}

    vector<int> path(int s, int t) const {
		vector<int> res;
		if (seen[t] != timer || dist[t] >= INF) return res;
		for (int v = t; v != -1; v = parent[v]) res.push_back(v);
		for (int i = 0, j = (int)res.size() - 1; i < j; ++i, --j)
			swap(res[i], res[j]);
		return res;
	}
};
