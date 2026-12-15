/**
 * Author:
 * Description: Calculate the modular inverses from $1$ to $maxval$ modular some modulus $mod$.
 * A modular inverse of an integer $a$ is an integer $x$ such that $xa \equiv 1 \pmod {mod}$
 */
#pragma once

vector<ll> modinverse(ll max_val, ll mod) {
    vector<ll> inv(max_val + 1);    
    inv[1] = 1;    
    for (int i = 2; i <= max_val; ++i) inv[i] = mod - (mod / i) * inv[mod % i] % mod;
    return inv;
}
