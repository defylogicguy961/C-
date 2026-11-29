/*************************
  Author: Defy logic guy
  22:08:10 - 28/11/2026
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
#define NAME "2182"

int binpow(int a, int b)
{
    int res = 1;
    a %= MOD;
    while (b > 0)
    {
        if (b & 1)
            res = res * a % MOD;
        (a *= a) %= MOD;
        b >>= 1;
    }
    return res;
}

void solve()
{
    int n;
    cin >> n;
    vector<pair<int, int>> f(n);
    int cnt = 1, cnt2 = 1;
    for (int i = 0; i < n; i++)
    {
        int x, k;
        cin >> x >> k;
        f[i] = {x, k};
        (cnt *= k + 1) %= MOD;
        (cnt2 *= k + 1) %= 2 * (MOD - 1);
    }
    int sum = 1;
    for (auto [x, k] : f)
    {
        int one = (binpow(x, k + 1) - 1 + MOD) % MOD;
        int two = binpow(x - 1, MOD - 2);
        (sum *= one * two % MOD) %= MOD;
    }
    int prod = 1;
    for (auto [x, k] : f)
    {
        int e;
        if (cnt2 % 2 == 0)
            e = (k % (MOD - 1)) * (cnt2 / 2) % (MOD - 1);
        else
            e = (k / 2) * cnt2 % (MOD - 1);
        (prod *= binpow(x, e)) %= MOD;
    }
    cout << cnt << ' ' << sum << ' ' << prod;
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
