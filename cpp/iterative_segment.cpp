struct SegTree {
    int node[N << 1];
    inline void build () {
        for (int i = 0; i < n; i++)
            cin >> node[i + n];
        for (int i = n - 1; i > 0; i--) 
            node[i] = max(node[i << 1], node[i << 1 | 1]);
    }
    inline void upd (int id, int val) {
        id += n - 1;
        node[id] = val;
        id >>= 1;
        while (id) {
            node[id] = max(node[id << 1], node[id << 1 | 1]);
            id >>= 1;
        }
    }
    inline int get (int l, int r) {
        l += n - 1;
        r += n - 1;
        int ans = 0;
        while (l < r) {
            if (l & 1) ans = max(ans, node[l++]);
            if (r & 1) ans = max(ans, node[--r]);
            l >>= 1, r >>= 1;
        }
        return ans;
    }
};