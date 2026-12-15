/**
 * Author:
 * Description: Returns the smallest $x > 0$ s.t. $a^x = b \pmod m$, or
 * $-1$ if no such $x$ exists. modLog(a,1,m) can be used to
 * calculate the order of $a$.
 */
#pragma once

ll discreteLog(ll a, ll b, ll m) {
    a %= m;
    b %= m;
    ll n = static_cast<ll>(sqrt(m)) + 1;

    unordered_map<ll, ll> babySteps;
    ll currentPow = 1;

    for (ll j = 1; j <= n; j++) {
        currentPow = (currentPow * a) % m;
        if (currentPow == b) return j;
        ll target = (currentPow * b) % m;
        babySteps[target] = j;
    }
    if (gcd(m, currentPow) != gcd(m, b)) return -1;

    ll giantStepMultiplier = currentPow;
    ll giantPow = currentPow;

    for (ll i = 2; i <= n + 1; ++i) {
        giantPow = (giantPow * giantStepMultiplier) % m;

        if (babySteps.count(giantPow)) {
            ll j = babySteps[giantPow];
            return n * i - j;
        }
    }

    return -1;
}
