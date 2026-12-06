/**
 *    author: TomDev - Tran Hoang Quan
 *    created: 2026-12-06 10:50:22
 *    country: Vietnam - VNM
 *    repo: github.com/TomDevX/CP-Archive
 * ----------------------------------------------------------
 *    title: Are They the Same?
 *    source: https://codeforces.com/problemset/problem/2280/A
 *    submission: https://codeforces.com/problemset/submission/2280/401050419
 *    status: AC
 * ----------------------------------------------------------
 *    tags: Implementation, Math, Trick
 *    complexity: O(n)
 *    metacognition: 
 *    note: second and third option to move can change the number but not the parity, but the first option can => any numbers can be turned into any another number with a suitable parity with option 1. But the twist is first option can only change the parity as same as k (cuz after multiplying 2 it becomes even, and +k will decide the final parity). So if the array is missing even numbers and k is even, we can complement numbers from the odd to even, and vice-versa
**/

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <string>
#include <utility>

using namespace std;

// --- [ DEBUGGING & LOCAL CONFIG ] ---
#if __has_include("TomDev.h") && defined(LOCAL)
    #include "TomDev.h"
    #define dbg(x,i) cerr << "BreakPoint(" << i << ") -> " << #x << " = " << (x) << '\n'
#else
    #define dbg(x,i)
#endif
#define NAH_I_WOULD_WIN 0

// --- [ MACROS ] ---
#define all(x,bonus) std::begin(x)+(bonus), std::end(x)
#define sub(x, st, ed) std::begin((x)) + (st), std::begin((x)) + (ed) + 1
#define filter(x,bonus) (x).erase(unique(std::begin((x))+(bonus), std::end((x))), std::end((x)))
#define rall(x,bonus) (x).rbegin(),(x).rend()-(bonus)
#define fastio ios_base::sync_with_stdio(false);cin.tie(NULL);
#define fi first
#define se second
#define eb emplace_back
#define sz(x) (int)(x).size()

// --- [ TYPES & ALIASES ] ---
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pll = pair<long long,long long>;
using pld = pair<long double,long double>;
using pii = pair<int,int>;
using pill = pair<int,long long>;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vll = vector<long long>;
using vvll = vector<vector<long long>>;
using vb = vector<bool>;
using vs = vector<string>;
using vpii = vector<pair<int,int>>;
using vpill = vector<pair<int,long long>>;
using vpll = vector<pair<long long,long long>>;

void setup(){
    if(!fopen("2280A.INP", "r")) return;
    freopen("2280A.INP", "r", stdin);
    freopen("2280A.OUT", "w", stdout);
}

// ----------------------- [ CONFIG & CONSTANTS ] -----------------------


// ----------------------- [ FUNCTIONS ] -----------------------


// ----------------------- [ MAIN ] -----------------------
void __TomDev(){
    int n,k;
    cin >> n >> k;

    int odda = 0, evena = 0;
    int oddb = 0, evenb = 0;

    for(int i = 1,x; i <= n; i++){
        cin >> x;
        if(x&1) odda++;
        else evena++;
    }

    for(int i = 1,x; i <= n; i++){
        cin >> x;
        if(x&1) oddb++;
        else evenb++;
    }

    if(evena < evenb){
        if(k % 2 == 0) cout << "YES\n";
        else cout << "NO\n";
    }
    else if(odda < oddb){
        if(k & 1) cout << "YES\n";
        else cout << "NO\n";
    }
    else{
        cout << "YES\n";
    }
}

int main(){
    fastio;
    setup();

    int tc = 1;
    cin >> tc;
    for(int t = 1; t <= tc; t++)
    {
        __TomDev();
    }
    return NAH_I_WOULD_WIN;
}