/*************************
  Author: Defy logic guy
  21:03:54 - 28/11/2026
*************************/
#include <bits/stdc++.h>
using namespace std;
ostream &operator<<(ostream &os, const string &s)
{
    os.write(s.data(), s.size());
    return os;
}
template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &prime) { return os << "(" << prime.first << ", " << prime.second << ")"; }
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
#define NAME "HELLO22_FLOWERS"

const int N = 2e6 + 7;
bool prime[N];
void sieve()
{
    fill(prime, prime + N, true);
    prime[0] = prime[1] = false;
    for (int i = 2; i * i <= N; i++)
        if (prime[i])
            for (int j = i * i; j < N; j += i)
                prime[j] = false;
}

void solve()
{
    int n, m;
    cin >> n >> m;
    int ans = 0;
    for (int x = 2; x <= n + m; x++)
    {
        if (!prime[x])
            continue;
        ans += (min(n, x - 1) - max(x - m, 1ll) + 1);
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

    sieve();

    while (tt--)
        solve();

    return 0;
}
