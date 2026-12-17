map<pair<int,int>,int>tree;
int MAXX = 1e5 + 5, MAXY = 1e5+5;

void update( int x, int y, int val )
{
    while( x <= MAXX )
    {
        int now = y;
        while( now <= MAXY )
        {
            tree[{x,now}] += val;
            now += now&(-now);
        }
        x += x&(-x);
    }
}

int get( int x, int y )
{
    int ans = 0;
    while( x > 0 )
    {
        int now = y;
        while( now > 0 )
        {
            if( tree.find({x,now}) != tree.end() )
                ans += tree[{x,now}];
            now -= now&(-now);
        }
        x -= x&(-x);
    }
    return ans;
}
/* USAGE: 1-indexed, 1 <= x <= MAXX, 1 <= y <= MAXY.
   update(x, y, v): a[x][y] += v;  get(x, y) = sum of a[1..x][1..y]
   rect (x1,y1)-(x2,y2): get(x2,y2) - get(x1-1,y2) - get(x2,y1-1) + get(x1-1,y1-1)
   map is slow (log^3): if MAXX*MAXY fits, use int tree[MAXX][MAXY];
   offline: compress coordinates first. */
