//optimize pordeli version
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2")

//optimize joi version
#pragma GCC optimize ("O3")
#pragma GCC optimize ("unroll-loops")
#pragma GCC target ("avx2")

//last option
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

//oof benjamin QI
#pragma GCC optimize("Ofast", "unroll-loops", "omit-frame-pointer","inline")
#pragma GCC option("arch=native","tune=native","no-zero-upper")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native,avx2")
// Put them BEFORE #include. If the judge CPU lacks AVX2 -> runtime error
// (illegal instruction): drop the target line. Ofast breaks strict float math.
