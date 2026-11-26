/*************************
  Author: Defy logic guy
  20:47:58 - 17/11/2026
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
#define NAME "948D"

struct Trie
{
    struct Node
    {
        int c[2] = {-1, -1}, cnt = 0;
    };

    vector<Node> t;

    Trie() { t.pb(); }

    void ins(int x, int val)
    {
        int u = 0;
        t[u].cnt += val;
        for (int i = 29; i >= 0; i--)
        {
            int b = (x >> i) & 1;
            if (t[u].c[b] == -1)
            {
                t[u].c[b] = t.size();
                t.pb();
            }
            u = t[u].c[b];
            t[u].cnt += val;
        }
    }

    int get(int x)
    {
        int u = 0, res = 0;
        for (int i = 29; i >= 0; i--)
        {
            int b = (x >> i) & 1;
            int v = t[u].c[b];
            if (v != -1 and t[v].cnt > 0)
                u = v;
            else
            {
                u = t[u].c[b ^ 1];
                res |= (1LL << i);
            }
        }
        return res;
    }
};

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int i = 0; i < n; i++)
        cin >> b[i];
    Trie trie;
    for (int i : b)
        trie.ins(i, 1);
    for (int i : a)
    {
        int ans = trie.get(i);
        cout << ans << ' ';
        trie.ins(i ^ ans, -1);
    }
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
