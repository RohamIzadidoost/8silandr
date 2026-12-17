/* SPEED (same complexity, smaller constant)
 - map counter -> compress + array (~20x); set of known
   values -> sorted vector + lower_bound; BFS queue ->
   array with head/tail; vec<vec> grid -> a[i * m + j].
 - int where it fits; const mod (never read from input);
   add/sub mod with an if instead of %.
 - Inner loop over the LAST index; matrix mult: i-k-j.
 - Multitest: clear only 1..n, never memset everything.
 - bitset: _Find_first(), _Find_next(i) walk set bits.
 - Submasks: for (s = m; s; s = (s - 1) & m), 3^n total.
 */
// Fast reader for 1e6+ numbers (NOT for interactive).
static char buf[1 << 25]; int bl, bp;
inline int gc() {
  if (bp == bl) {
    bl = fread(buf, 1, sizeof buf, stdin), bp = 0;
    if (bl <= 0) return -1;
  }
  return buf[bp++];
}
inline long long readInt() {
  int c = gc();
  while (c != '-' && (c < '0' || c > '9')) c = gc();
  bool neg = c == '-'; if (neg) c = gc();
  long long x = 0;
  for (; '0' <= c && c <= '9'; c = gc())
    x = x * 10 + c - '0';
  return neg ? -x : x;
}
// Barrett: a * b % m, m read at run time (1 <= m < 2^31,
// a, b < m). About 2-3x faster than % on a variable m.
struct Barrett {
  unsigned m; unsigned long long im;
  Barrett(unsigned m) : m(m), im(~0ULL / m + 1) {}
  unsigned mul(unsigned a, unsigned b) const {
    unsigned long long z = 1ULL * a * b, x =
      (unsigned long long)((unsigned __int128)z * im >> 64);
    unsigned v = (unsigned)(z - x * m);
    return m <= v ? v + m : v;
  }
};
