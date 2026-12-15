/**
 * Author: 
 * Description: Union find structure with rollback.
 * Time: find : O(\alpha(n)), join : O(\alpha(n))
 */
#pragma once

struct RBUF {
	vector<ll> parent;
	vector<pair<ll,ll>> st;
	RBUF(ll n) : parent(n, -1) {}
	ll size(ll x) { return -parent[find(x)]; }
	ll find(ll x) { 
		return parent[x] < 0 ? x : parent[x] = find(parent[x]); 
	}
	ll time() {return st.size();}
	void rollback(ll t) {
		for(ll i=time();i>t;i--) parent[st[i].first] = st[i].second;
		st.resize(t);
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
