/**
 * Author: 
 * Description: Basic union find structure.
 * Time: find : O(\alpha(n)), join : O(\alpha(n))
 */
#pragma once

struct UF {
	vector<ll> parent;
	UF(ll n) : parent(n, -1) {}
	ll size(ll x) { return -parent[find(x)]; }
	ll find(ll x) { 
		return parent[x] < 0 ? x : parent[x] = find(parent[x]); 
	}
	bool join(ll a, ll b) {
		a = find(a), b = find(b);
		if (a == b) return false;
		if (parent[a] > parent[b]) swap(a, b);
		parent[a] += parent[b]; 
		parent[b] = a;
		return true;
	}
};
