/*************************
  Author: Defy logic guy
  20:52:49 - 27/11/2026
*************************/
#include <bits/stdc++.h>
using namespace std;
ostream &operator<<(ostream &os, const string &s)
{
    os.write(s.data(), s.size());
    return os;
}
template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &p) { return os << "(" << p.first << ", " << p.second << ")"; }
template <typename T>
auto operator<<(ostream &os, const T &c) -> typename enable_if<!is_same<T, string>::value, decltype(c.begin(), c.end(), os)>::type
{
    for (auto it = c.begin(); it != c.end(); it++)
        os << (it == c.begin() ? "{" : ", ") << *it;
    return os << "}";
}
#define dbg(x) cerr << #x << " = " << (x) << '\n';
#define int long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define maxall(x) *max_element(all(x))
#define minall(x) *min_element(all(x))
#define heap priority_queue
#define pb emplace_back
#define MOD 1000000007
#define NAME "SSTORM"

void solve()
{
    int n, m, q, k;
    cin >> n >> m >> q >> k;
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];
    vector<pair<int, int>> p(q);
    for (int i = 0; i < q; i++)
        cin >> p[i].first >> p[i].second;
    vector<vector<pair<int, int>>> ev(q);
    while (k--)
    {
        int w, r1, r2, x, y;
        cin >> w >> r1 >> r2 >> x >> y;
        for (int i = 0; i < q; i++)
            if (p[i] == make_pair(x, y))
            {
                ev[i].pb(r1, w);
                ev[i].pb(r2 - 1, -w);
                break;
            }
    }
    vector<vector<int>> dmg(n, vector<int>(m));
    for (int t = 0; t < q; t++)
    {
        auto &v = ev[t];
        sort(all(v));
        int sz = v.size();
        vector<int> sf(sz + 1);
        for (int i = sz - 1; i >= 0; i--)
            sf[i] = sf[i + 1] + v[i].second;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
            {
                int d = abs(i + 1 - p[t].first) + abs(j + 1 - p[t].second);
                int id = lower_bound(all(v), d, [](const pair<int, int> &a, int x)
                                     { return a.first < x; }) -
                         v.begin();
                dmg[i][j] += sf[id];
            }
    }
    int ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            ans += min(a[i][j], dmg[i][j]);
    cout << ans;
}

signed main()
{
    if (fopen(NAME ".INP", "r"))
    {
        freopen(NAME ".INP", "r", stdin);
        freopen(NAME ".OUT", "w", stdout);
    }

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt = 1;
    // cin >> tt;

    while (tt--)
        solve();

    return 0;
}
