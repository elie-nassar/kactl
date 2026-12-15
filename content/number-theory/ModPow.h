/**
 * Author:
 * Description: Calculate efficiently $b^e \pmod {mod}$
 */
#pragma once

ll modpow(ll b, ll e, ll mod) {
	ll ans = 1;
	for (; e; b = b * b % mod, e /= 2)
		if (e & 1) ans = ans * b % mod;
	return ans;
}
