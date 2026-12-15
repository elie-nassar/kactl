/**
 * Author: 
 * Description: Useful for answering range queries over an array efficiently. Change merge method.
 * Time: query : O(log(n)), update : O(log(n))
 */
#pragma once

struct SegTree {
    ll n;
    vector<ll> tree;
    const ll NEUTRAL = LLONG_MIN;

    ll merge(ll a, ll b) {return max(a, b);}

    SegTree(ll size) {n = size; tree.assign(4*n, NEUTRAL);}

    void build(const vector<ll>& arr, ll node, ll start, ll end) {
        if (start == end) {tree[node] = arr[start]; return;}
        ll mid = (start + end) / 2;
        build(arr, 2 * node, start, mid);
        build(arr, 2 * node + 1, mid + 1, end);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(ll node, ll start, ll end, ll idx, ll val) {
        if (start == end) {tree[node] = val; return;}
        ll mid = (start + end) / 2;
        if (idx <= mid) update(2 * node, start, mid, idx, val);
        else update(2 * node + 1, mid + 1, end, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    ll query(ll node, ll start, ll end, ll l, ll r) {
        if (r < start || end < l) return NEUTRAL;
        if (l <= start && end <= r) return tree[node]; 
        ll mid = (start + end) / 2;
        ll left_res = query(2 * node, start, mid, l, r);
        ll right_res = query(2 * node + 1, mid + 1, end, l, r);
        return merge(left_res, right_res);
    }

    void build(const vector<ll>& arr) { build(arr, 1, 0, n - 1); }
    void update(ll idx, ll val) { update(1, 0, n - 1, idx, val); }
    ll query(ll l, ll r) { return query(1, 0, n - 1, l, r); }
};