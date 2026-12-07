/*************************
  Author: Defy logic guy
  20:00:50 - 05/12/2026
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
#define NAME "2190"

const double EPS = 1e-9;
class Vec
{
public:
    struct Pt
    {
        double x, y;
        Pt(double x = 0, double y = 0) : x(x), y(y) {}
        bool operator==(const Pt &other) const { return abs(x - other.x) < EPS and abs(y - other.y) < EPS; }
    };
    Pt st, end;
    double len = 0.0;
    Vec(double x1 = 0, double y1 = 0, double x2 = 0, double y2 = 0) : st(x1, y1), end(x2, y2) { len = hypot(x2 - x1, y2 - y1); }
    Vec(const Pt &s, const Pt &e) : st(s), end(e) { len = hypot(e.x - s.x, e.y - s.y); }
    Pt direction() const { return Pt(end.x - st.x, end.y - st.y); }
    static double dot(const Vec &a, const Vec &b)
    {
        Pt da = a.direction();
        Pt db = b.direction();
        return da.x * db.x + da.y * db.y;
    }
    static double cross(const Vec &a, const Vec &b)
    {
        Pt da = a.direction();
        Pt db = b.direction();
        return da.x * db.y - da.y * db.x;
    }
    static bool haveCommonPoint(const Vec &a, const Vec &b)
    {
        return (a.st == b.st or a.st == b.end or a.end == b.st or a.end == b.end);
    }
    static double angleBetween(const Vec &a, const Vec &b)
    {
        if (!haveCommonPoint(a, b))
            return -1.0;
        if (a.len < 1e-9 || b.len < 1e-9)
            return -1.0;
        double d = dot(a, b);
        double cosAngle = d / (a.len * b.len);
        cosAngle = min(1.0, max(-1.0, cosAngle));
        return acos(cosAngle);
    }
    Vec operator+(const Vec &other) const { return Vec(st.x + other.st.x, st.y + other.st.y, end.x + other.end.x, end.y + other.end.y); }
    Vec operator-(const Vec &other) const { return Vec(st.x - other.st.x, st.y - other.st.y, end.x - other.end.x, end.y - other.end.y); }
    bool operator==(const Vec &other) const { return st == other.st and end == other.end; }
};

int sign(double x)
{
    if (x > EPS)
        return 1;
    if (x < -EPS)
        return -1;
    return 0;
}

static double cross(const Vec::Pt &a, const Vec::Pt &b, const Vec::Pt &c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

static double dot(const Vec::Pt &a, const Vec::Pt &b, const Vec::Pt &c)
{
    return (a.x - b.x) * (c.x - b.x) + (a.y - b.y) * (c.y - b.y);
}

bool onSegment(const Vec::Pt &a, const Vec::Pt &b, const Vec::Pt &p)
{
    return sign(cross(a, b, p)) == 0 and sign(dot(a, p, b)) <= 0;
}

bool intersect(const Vec &ab, const Vec &cd)
{
    Vec::Pt A = ab.st;
    Vec::Pt B = ab.end;
    Vec::Pt C = cd.st;
    Vec::Pt D = cd.end;
    int s1 = sign(cross(A, B, C));
    int s2 = sign(cross(A, B, D));
    int s3 = sign(cross(C, D, A));
    int s4 = sign(cross(C, D, B));
    if (s1 * s2 < 0 and s3 * s4 < 0)
        return true;
    if (s1 == 0 and onSegment(A, B, C))
        return true;
    if (s2 == 0 and onSegment(A, B, D))
        return true;
    if (s3 == 0 and onSegment(C, D, A))
        return true;
    if (s4 == 0 and onSegment(C, D, B))
        return true;
    return false;
}

void solve()
{
    Vec::Pt a, b, c, d;
    cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
    Vec AB(a, b), CD(c, d);
    cout << (intersect(AB, CD) ? "YES" : "NO") << '\n';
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

    while (tt--)
        solve();

    return 0;
}
