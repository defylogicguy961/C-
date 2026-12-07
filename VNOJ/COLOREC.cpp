/*************************
  Author: Defy logic guy
  21:09:39 - 01/12/2026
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
#define NAME "COLOREC"

void solve()
{
    int n;
    cin >> n;
    vector<vector<int>> a(401, vector<int>(401));
    for (int i = 0; i < n; i++)
    {
        int x, y, c;
        cin >> x >> y >> c;
        a[x + 200][y + 200] = c;
    }
    int ans = 0;
    for (int x1 = 0; x1 <= 400; x1++)
        for (int x2 = x1 + 1; x2 <= 400; x2++)
        {
            vector<int> cnt(16);
            for (int y = 0; y <= 400; y++)
            {
                int c1 = a[x1][y], c2 = a[x2][y];
                if (c1 == 0 or c2 == 0 or c1 == c2)
                    continue;
                int m = (1ll << (c1 - 1)) | (1ll << (c2 - 1));
                cnt[m]++;
            }
            for (int m = 1; m < 16; m++)
                if (m < (15 ^ m))
                    ans += cnt[m] * cnt[15 ^ m];
        }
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
