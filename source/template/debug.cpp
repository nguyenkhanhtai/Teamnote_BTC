// Debug build: g++ -std=c++17 -O2 -g -DLOCAL -Wall -Wextra -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG a.cpp -o a
// Note: ASan/UBSan bat OOB/overflow; _GLIBCXX_DEBUG bat vector/iter OOB (tat khi do TLE).
void _pr(const string& s){ cerr<<'"'<<s<<'"'; }
void _pr(const char* s){ cerr<<'"'<<s<<'"'; }
template<class A,class B> void _pr(const pair<A,B>& p);
template<class T, class = enable_if_t<is_arithmetic_v<T>>> void _pr(T x){ cerr<<x; }
template<class T, class = decltype(declval<T>().begin()), class = enable_if_t<!is_same_v<T,string>>>
void _pr(const T& v){ cerr<<'['; int f=0; for(const auto& x:v){ if(f++) cerr<<", "; _pr(x); } cerr<<']'; }
template<class A,class B> void _pr(const pair<A,B>& p){ cerr<<'('; _pr(p.first); cerr<<", "; _pr(p.second); cerr<<')'; }
void _dbg(){ cerr<<"]\n"; }
template<class H,class... T> void _dbg(const H& h,const T&... t){ _pr(h); if constexpr(sizeof...(t)) cerr<<", "; _dbg(t...); }
#ifdef LOCAL
#define deb(...) do{ cerr<<"L"<<__LINE__<<" ["<<#__VA_ARGS__<<"] = ["; _dbg(__VA_ARGS__); }while(0)
#else
#define deb(...) do{}while(0)
#endif
// Timer: auto t0=chrono::steady_clock::now();
//   auto ms=chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now()-t0).count();
// Gen: mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
//   auto rnd=[&](long long l,long long r){ return uniform_int_distribution<long long>(l,r)(rng); };
//   Tree(n): for(int i=2;i<=n;i++) cout<<rnd(1,i-1)<<' '<<i<<'\n'; // shuffle labels neu can
//   Graph(n,m): set<pair<int,int>> E; while((int)E.size()<m){ int u=rnd(1,n),v=rnd(1,n); if(u!=v) E.insert(minmax(u,v)); }
// Stress test (bash):
//   g++ -O2 gen.cpp -o gen && g++ -O2 brute.cpp -o brute && g++ -O2 -fsanitize=address,undefined sol.cpp -o sol
//   for ((t=1;;t++)); do ./gen>in && ./sol<in>o1 && ./brute<in>o2;
//     diff -w o1 o2 || { echo "WA test $t"; break; }; ((t%100==0)) && echo "OK $t"; done
