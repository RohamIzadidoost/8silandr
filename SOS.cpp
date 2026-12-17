// iterate over all the masks
for (int mask = 0; mask < (1<<n); mask++){
	F[mask] = A[0];
    // iterate over all the subsets of the mask
    for(int i = mask; i > 0; i = (i-1) & mask){
    	F[mask] += A[i];
    }
}
// ^ O(3^n). Faster O(n 2^n) SOS DP, F[mask] = sum of A[sub], sub of mask:
for (int i = 0; i < (1 << n); i++) F[i] = A[i];
for (int b = 0; b < n; b++)
	for (int mask = 0; mask < (1 << n); mask++)
		if (mask >> b & 1) F[mask] += F[mask ^ (1 << b)];
// over supersets: if (!(mask >> b & 1)) F[mask] += F[mask | (1 << b)];
// inverse (Mobius): same loops with -= .  Submask loop: i = (i - 1) & mask.
