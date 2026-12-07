/*************************
  Author: Defy logic guy
  20:26:05 - 01/12/2026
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
#define NAME "1462E2"

const int N = 2e5 + 5;
int f[N], invf[N];

int binpow(int b, int e)
{
    int res = 1;
    while (e)
    {
        if (e & 1)
            (res *= b) %= MOD;
        (b *= b) %= MOD;
        e >>= 1;
    }
    return res;
}

int C(int n, int k)
{
    if (n < k or k < 0)
        return 0;
    return f[n] * invf[k] % MOD * invf[n - k] % MOD;
}

void pre()
{
    f[0] = 1;
    for (int i = 1; i < N; i++)
        f[i] = f[i - 1] * i % MOD;
    invf[N - 1] = binpow(f[N - 1], MOD - 2);
    for (int i = N - 2; i >= 0; i--)
        invf[i] = invf[i + 1] * (i + 1) % MOD;
}

void solve()
{
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    sort(all(a));
    int ans = 0, l = 0;
    for (int i = 0; i < n; i++)
    {
        while (a[i] - a[l] > k)
            l++;
        (ans += C(i - l, m - 1)) %= MOD;
    }
    cout << ans << '\n';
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
    cin >> tt;

    pre();

    while (tt--)
        solve();

    return 0;
}
