/*
 * adventofcode.cpp
 *
 * Author: Mihai Feier
 */
#include "days.h"

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <stack>
#include <array>
#include <functional>
#include <numeric>
#include <unordered_set>
#include <unordered_map>
#include <thread>
#include <optional>
#include <cassert>

//-----------------------------------------------------------------------------
DAY(12, utils::FileReader& reader, int part) {
    if (part == 2) return;
    long long res = 0;
    using Map = std::tuple<std::vector<std::string>, int, int>;
    std::unordered_map<char, Map> rec, mun;
    for (auto line : reader) {
        char c = 0;
        if (line.read("Room \"%c\":", &c)) {
            reader.nextLine();
            rec[c] = reader.readMatrix();
            mun[c] = reader.readMatrix();
            reader.nextLine();
        }
    }
    using M = std::array<std::array<long long, 4>, 4>;
    std::unordered_map<char, M> d4;
    for (auto& [c, mm] : mun) {
        auto& [map, n, m] = mm;
        std::array<utils::Coord, 4> dest;
        for (int k = 0; k < 4; ++k) {
            const auto d = utils::dir::UDLR[k];
            dest[k] = {(n / 2) * (1 + d.i), (m / 2) * (1 + d. j)};
        }
        for (int k = 0; k < 4; ++k) {
            std::unordered_set<utils::Coord> vis;
            std::queue<std::pair<utils::Coord, int>> q;
            q.push({dest[k], 1});
            vis.insert(dest[k]);
            while (!q.empty()) {
                const auto [pos, dis] = q.front();
                q.pop();
                for (auto d : utils::dir::UDLR) {
                    const auto p = pos + d;
                    if (p.inside(n, m) && map[p.i][p.j] == '.' && vis.find(p) == vis.end()) {
                        q.push({p, dis + 1});
                        vis.insert(p);
                        auto it = std::find(dest.begin(), dest.end(), p);
                        if (it != dest.end()) {
                            int kk = std::distance(dest.begin(), it);
                            if (k != kk) {
                                d4[c][k][kk] = dis + 1;
                            }
                        }
                    }
                }
            }
        }
    }
    PRINT2F(d4);
    for (int rep = 0; rep < 9; ++rep) {
        std::unordered_map<char, M> d42;
        for (auto& [c, mm] : rec) {
            auto& [map, n, m] = mm;
            assert(n == m); // assuming n == m
            for (int k = 0; k < 4; ++k) {
                //for (int i = 1; i < n - 1; ++i) { // margin walk
                int i = n / 2; // assume that we have connections only between centers of the squares
                const utils::Coord p = {(k < 2? (k % 2) * (n - 1): i), (k < 2? i: (k % 2) * (n - 1))};
                std::unordered_set<std::pair<utils::Coord, int>> vis;
                using E = std::tuple<long long, utils::Coord, int>;
                std::priority_queue<E, std::vector<E>, std::greater<E>> q;
                vis.insert({p, k});
                q.push({0, p, k});
                //PRINT2F(c, p);
                while (!q.empty()) {
                    const auto [dis, pos, kp] = q.top();
                    //PRINT2F(pos, dis, kp);
                    q.pop();
                    if (!pos.inside(n, m)) {
                        int k2 = pos.i < 0? 0: pos.i >= n? 1: pos.j < 0? 2: 3;
                        if (k != k2) {
                            //PRINT2F(c, i, k, kp, k2, pos, dis);
                            d42[c][k][k2] = dis;
                        }
                        continue;
                    }
                    const char sym = map[pos.i][pos.j];
                    const auto& dd = d4[sym];
                    for (int kk = 0; kk < 4; ++kk) {
                        const auto p = pos + utils::dir::UDLR[kk];
                        if (dd[kp][kk]) { // let it go outside
                            q.push({dis + dd[kp][kk], p, kk ^ 1});
                            vis.insert({p, kk ^ 1});
                        }
                    }
                }
            }
        }
        //PRINT(d42['T'][2][3]);
        //PRINT2F(d42);
        std::swap(d4, d42);
    }
    res = d4['T'][2][3] - 1;
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
struct Day11_Instr {
    long long val;
    long long a;
    char sign;
    char cond;
};

DAY(11, utils::FileReader& reader, int part) {
    long long res = 0;
    using Instr = Day11_Instr;
    std::vector<Instr> ins;
    for (auto line : reader) {
        long long a = 0;
        char c;
        Instr ii;
        if (line.read("acc = acc + %lld", &a)) {
            ii = {a, 0ll, '+', 0};
        } else if (line.read("acc = %lld - acc", &a)) {
            ii = {a, 0ll, '-', 0};
        }
        if (line.read(" if acc %c %lld", &c, &a)) {
            ii.a = a;
            ii.cond = c;
        }
        ins.push_back(ii);
    }
    const auto eval = [](const Instr& ii, long long x) {
        return !ii.cond || (ii.cond == '>'? (x > ii.a): (x < ii.a));
    };
    if (part == 1) {
        res = 2026;
        for (const auto& ii : ins) {
            if (!eval(ii, res)) continue;
            res = (ii.sign == '+'? res + ii.val: ii.val - res);
        }
    } else {
        using Interv = std::pair<long long, long long>;
        std::vector<Interv> interv{{2026, 2026}};
        for (int i = ins.size() - 1; i >= 0; --i) {
            const auto& ii = ins[i];
            std::vector<Interv> iv2;
            for (const auto [a,b] : interv) {
                auto a2 = (ii.sign == '+'? a - ii.val: ii.val - b);
                auto b2 = (ii.sign == '+'? b - ii.val: ii.val - a);
                if (ii.cond) {
                    if (ii.cond == '<') {
                        iv2.push_back({a2, std::min(ii.a - 1, b2)});
                        iv2.push_back({std::max(a, ii.a), b});
                    } else {
                        iv2.push_back({a, std::min(ii.a, b)});
                        iv2.push_back({std::max(a2, ii.a + 1), b2});
                    }
                } else {
                    iv2.push_back({a2, b2});
                }
            }
            std::sort(iv2.begin(), iv2.end());
            interv.clear();
            for (const auto iv : iv2) {
                if (iv.second < iv.first) continue;
                if (interv.empty() || interv.back().second + 1 < iv.first) {
                    interv.push_back(iv);
                } else if (interv.back().second < iv.second) {
                    interv.back().second = iv.second;
                }
            }
        }
        for (const auto [a,b] : interv) {
            res += b - a + 1;
        }
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
int Day10_part1(std::vector<std::string>& map) {
    const int n = map.size();
    const int m = map[0].size();
    int res = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (map[i][j] == '@') {
                std::queue<std::pair<utils::Coord, int>> q;
                q.push({{i, j}, 0});
                bool found = false;
                while (!q.empty() && !found) {
                    auto [pos, dist] = q.front();
                    q.pop();
                    for (auto d : utils::dir::UDLR) {
                        const auto p = pos + d;
                        if (map[p.i][p.j] == '.') {
                            q.push({p, dist + 1});
                            map[p.i][p.j] = 'x';
                        } else if (map[p.i][p.j] == 'S') {
                            res += dist + 1;
                            found = true;
                        }
                    }
                }
            }
        }
    }
    //PRINT(res);
    return res;
}

int Day10_part2(std::vector<std::string>& map) {
    const int n = map.size();
    const int m = map[0].size();
    int res = 0;
    std::queue<std::pair<utils::Coord, int>> qd;
    using E = std::array<unsigned char, 24>;
    E pos{};
    int np = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (map[i][j] == '@') {
                pos[np++] = i;
                pos[np++] = j;
            } else if (map[i][j] == 'S') {
                qd.push({{i, j}, 0});
            }
        }
    }
    std::vector<std::vector<int>> dat(n, std::vector<int>(m));
    while (!qd.empty()) {
        const auto [pos, dist] = qd.front();
        qd.pop();
        for (const auto d : utils::dir::UDLR) {
            const auto p = pos + d;
            if ((map[p.i][p.j] == '.' || map[p.i][p.j] == '@') && dat[p.i][p.j] == 0) {
                dat[p.i][p.j] = dist + 1;
                qd.push({p, dist + 1});
            }
        }
    }
    using QE = std::tuple<int, int, E>;
    std::priority_queue<QE, std::vector<QE>, std::greater<QE>> q;
    std::unordered_set<E> vis;
    q.push({0, 0, pos});
    vis.insert(pos);
    while (!q.empty()) {
        auto [edist, dist, pos] = q.top();
        q.pop();
        for (auto d : utils::dir::UDLR) {
            int mdat = 0;
            auto pos2 = pos;
            for (int i = 0; i < np; i += 2) {
                const auto p = utils::Coord{pos[i], pos[i + 1]} + d;
                if (map[p.i][p.j] != '#') {
                    pos2[i] = p.i;
                    pos2[i + 1] = p.j;
                }
                mdat = std::max(mdat, dat[pos2[i]][pos2[i + 1]]);
            }
            if (mdat == 0) {
                //PRINT(dist + 1);
                return dist + 1;
            }
            if (vis.find(pos2) == vis.end()) {
                q.push({mdat + dist, dist + 1, pos2});
                vis.insert(pos2);
            }
        }
    }
    return -1;
}

DAY(10, utils::FileReader& reader, int part) {
    long long res = 1;
    std::vector<std::string> lines;
    for (auto line : reader) {
        auto s = line.get();
        if (!s.empty()) {
            lines.push_back(std::string(s));
        } else {
            res *= part == 1? Day10_part1(lines): Day10_part2(lines);
            lines.clear();
        }
    }
    res *= part == 1? Day10_part1(lines): Day10_part2(lines);
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
struct Day9_PathElem {
    utils::Coord p;
    char c; // map char
    int d; // going in
};

bool operator==(const Day9_PathElem& a, const Day9_PathElem& b) { return a.p == b.p && a.c == b.c; }

DAY(9, utils::FileReader& reader, int part) {
    long long res = 0;
    auto [map, n, m] = reader.readMatrix();
    enum { U = 0, D = 1, L = 2, R = 3, F = 0, B = 1, P = 2 };
    std::unordered_map<char, int> ms = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
    std::array<const char*, 4> pipes = {"|F7", "|LJ", "-FL", "-7J"};
    bool done = false;
    while (!done) {
        done = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (map[i][j] != '.') continue;
                std::array<int, 4> a{};
                for (int k = 0; k < 4; ++k) {
                    const auto p = utils::Coord(i, j) + utils::dir::UDLR[k];
                    if (!p.inside(n, m) || map[p.i][p.j] == '#') {
                        a[k] = B;
                    } else if (strchr(pipes[k], map[p.i][p.j])) {
                        a[k] = P;
                    } else {
                        a[k] = map[p.i][p.j] == '.'? F: B;
                    }
                }
                char repl = '.';
                if ((a[U] == B && a[D] == B) || (a[L] == P && a[R] == P)) {
                    repl = '-';
                } else if ((a[L] == B && a[R] == B) || (a[U] == P && a[D] == P)) {
                    repl = '|';
                } else if ((a[U] == B && a[L] == B) || (a[D] == P && a[R] == P)) {
                    repl = 'F';
                } else if ((a[U] == B && a[R] == B) || (a[D] == P && a[L] == P)) {
                    repl = '7';
                } else if ((a[D] == B && a[L] == B) || (a[U] == P && a[R] == P)) {
                    repl = 'L';
                } else if ((a[D] == B && a[R] == B) || (a[U] == P && a[L] == P)) {
                    repl = 'J';
                }
                if (repl != '.') {
                    map[i][j] = repl;
                    done = false;
                }
            }
        }
    }
    //PRINT(map);
    if (part == 2) {
        // find patches of '.' and all paths entering each patch
        std::vector<std::vector<utils::Coord>> ends;
        std::unordered_map<utils::Coord, int> c2d;
        //std::unordered_map<utils::Coord, int> c2end;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (map[i][j] == '.') {
                    auto& end = ends.emplace_back();
                    std::vector<utils::Coord> q;
                    q.push_back({i, j});
                    map[i][j] = ',';
                    for (int e = 0; e < q.size(); e++) {
                        const auto p = q[e];
                        for (int k = 0; k < 4; ++k) {
                            const auto pp = p + utils::dir::UDLR[k];
                            if (pp.inside(m, n)) {
                                if (map[pp.i][pp.j] == '.') {
                                    q.push_back(pp);
                                    map[pp.i][pp.j] = ',';
                                } else if (strchr(pipes[k], map[pp.i][pp.j])) {
                                    end.push_back(p);
                                    c2d[p] = k;
                                    //c2end[p] = ends.size() - 1;
                                }
                            }
                        }
                    }
                    //PRINT(q, ends);
                }
            }
        }
        // compute coord -> coord pairs through existing pipes
        std::unordered_map<utils::Coord, utils::Coord> c2c;
        auto m2 = map;
        for (auto [pp, pd] : c2d) {
            if (c2c.find(pp) == c2c.end()) {
                int d = pd;
                auto p = pp + utils::dir::UDLR[d];
                while (map[p.i][p.j] != ',') {
                    const auto c = map[p.i][p.j];
                    switch (c) {
                        case '|' :
                        case '+' : break;
                        case 'F' : d = (d == U? R: D); break;
                        case '7' : d = (d == U? L: D); break;
                        case 'L' : d = (d == D? R: U); break;
                        case 'J' : d = (d == D? L: U); break;
                    }
                    p = p + utils::dir::UDLR[d];
                }
                c2c[pp] = p;
                c2c[p] = pp;
            }
        }
        std::array<char*, 4> chr_for = {"|?7F", "?|JL", "LF-?", "J7?-"}; // char for dir x dir
        using PV = std::vector<Day9_PathElem>;
        const auto find_in_path = [](const PV& pth, const utils::Coord& p) {
            return std::find_if(pth.begin(), pth.end(), [&p](const auto& pe) { return pe.p == p; }) != pth.end();
        };
        const auto find_path = [&](utils::Coord p, PV start = {}) {
            std::vector<PV> sol;
            std::queue<PV> q;
            start.push_back({c2c[p], 'i', 0}); // adding c2c to this to avoid creating a loop
            start.push_back({p, '?', c2d[p] ^ 1}); // start point
            q.push(start);
            while (!q.empty()) {
                auto pth = q.front();
                q.pop();
                auto& [p, c, d] = pth.back();
                for (int k = 0; k < 4; ++k) {
                    const auto pp = p + utils::dir::UDLR[k];
                    if (pp.inside(m, n) && map[pp.i][pp.j] == ',') {
                        if (!find_in_path(pth, pp)) {
                            c = chr_for[d][k];
                            auto pth2 = pth;
                            pth2.push_back({pp, '?', k});
                            if (c2d.find(pp) == c2d.end()) {
                                q.push(std::move(pth2));
                            } else {
                                const int dd = c2d[pp];
                                pth2.back().c = chr_for[k][dd];
                                sol.push_back(std::move(pth2));
                            }
                        }
                    }
                }
            }
            return sol;
        };
        const auto find_rest_of_paths = [&](const std::vector<PV>& sol, const std::vector<utils::Coord>& ends) {
            std::vector<PV> full_sol;
            std::queue<PV> q;
            for (auto& v : sol) q.push(v);
            while (!q.empty()) {
                auto pth = q.front();
                for (auto& [p, c, _] : pth) if (c == 'i') p = {0, 0};
                q.pop();
                bool found = false;
                for (const auto& pp : ends) {
                    if (map[pp.i][pp.j] == ',' && !find_in_path(pth, pp)) {
                        auto ss = find_path(pp, pth);
                        for (auto& v : ss) q.push(v);
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    bool bad = false; // eliminate all that don't fully cover empty spaces
                    for (const auto& [p, c, _] : pth) {
                        if (p != utils::Coord{0, 0}) {
                            for (auto d : utils::dir::UDLR) {
                                const auto pp = p + d;
                                if (pp.inside(m, n) && map[pp.i][pp.j] == ',' && !find_in_path(pth, pp)) {
                                    bad = true;
                                }
                            }
                        }
                    }
                    if (!bad) {
                        full_sol.push_back(pth);
                    }
                }
            }
            return full_sol;
        };

        bool done = false;
        while (!done) {
            done = true;
            for (int i = 0; i < ends.size(); ++i) {
                std::vector<utils::Coord> ne;
                for (const auto& p : ends[i]) {
                    if (map[p.i][p.j] == ',') {
                        auto sol = find_path(p);
                        if (sol.size() == 0) {
                            c2c[p] = utils::Coord{0,0}; // prepare to close final loop
                            sol = find_path(p);
                        }
                        if (sol.size() != 1 && done) {
                            auto full_sol = find_rest_of_paths(sol, ends[i]);
                            sol.clear();
                            for (auto &pth : full_sol) {
                                auto it = std::find_if(pth.begin() + 1, pth.end(), [](const auto& pe) { return pe.p.i == 0; });
                                if (it != pth.end()) {
                                    pth.resize(std::distance(pth.begin(), it));
                                }
                                if (sol.empty() || sol[0] != pth) {
                                    sol.push_back(pth);
                                }
                            }
                            //PRINT(p, full_sol.size(), sol.size());
                        }
                        if (sol.size() == 1) {
                            for (int i = 1; i < sol[0].size(); ++i) {
                                const auto& [p, c, _] = sol[0][i];
                                map[p.i][p.j] = c;
                            }
                            // extend connection in c2c
                            const auto pp = sol[0].back().p;
                            const auto p1 = c2c[p];
                            const auto p2 = c2c[pp];
                            c2c[p1] = p2;
                            c2c[p2] = p1;
                            done = false;
                        } else {
                            ne.push_back(p);
                        }
                    }
                }
                std::swap(ends[i], ne); // keep only unused ends
            }
        }
        // PRINT2F(map);
        const auto still_open = std::accumulate(map.begin(), map.end(), (size_t)0, [](size_t a, const auto& line) { return a + std::count(line.begin(), line.end(), ','); } );
        PRINT(still_open);
    }
    const auto print_time = [&](char c, int i, int j) { return ms[c] * (1 + i + j * 1000); };
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (map[i][j] != '.' && map[i][j] != '#') {
                res += print_time(map[i][j], i, j);
            }
        }
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
DAY(8, utils::FileReader& reader, int part) {
    char seed[10];
    long long start;
    int length;
    reader.nextLine();
    reader.getLine().read("Seed: %s", seed);
    reader.nextLine();
    reader.getLine().read("Password start: %lld", &start);
    reader.nextLine();
    reader.getLine().read("Password length: %d", &length);
    start--;
    if (part == 2) {
        start += 100000000000000;
    }
    bool rev = false;
    // reduce start while we have the generated part still from one chunk
    while (true) {
        auto s = start - (int)strlen(seed);
        long long n = sqrt(2 * s);
        // 1 + 2 + .. + ? > s + length
        // (n + 1) * n / 2 > s + lenth
        while ((n + 1) * n / 2 <= s + length) {
            n++;
        }
        auto p = s - (n - 1) * n / 2;
        if (p >= 0) {
            p = n - length - p;
            start = n - 1 + p;
            rev = true;
        } else {
            break;
        }
    }
    std::string pass = seed;
    int n = 1;
    while (pass.length() <= start + length) {
        for (int i = 0; i < n; ++i) {
            pass.push_back(pass[2 * n - 2 - i]);
        }
        n++;
    }
    auto res = pass.substr(start, length);
    if (rev) {
        std::reverse(res.begin(), res.end());
    }
    if (part == 1 && res != "gfdnbpnvpfdnvrgf") PRINT("wrong", res);
    printf("Res%d = %s\n", part, res.c_str());
}
//-----------------------------------------------------------------------------
struct Day7_instr {
    int type;
    int b, c;
    utils::Coord p;
};

DAY(7, utils::FileReader& reader, int part) {
    utils::StringToIdMap sid;
    const int E = sid.set("");
    using Instr = Day7_instr;
    std::unordered_map<int, std::vector<Instr>> ins;
    std::vector<int> ok(1000);
    for (auto line : reader) {
        char a[10], b[10], c[10];
        int x, y;
        Instr ii;
        if (line.read("%s is at %d,%d", &a, &x, &y)) {
            ii = Instr{1, E, E, {x, y}};
        } else if (line.read("%s is %d,%d from %s", &a, &x, &y, b)) {
            ii = Instr{2, sid.set(b), E, {x, y}};
        } else if (line.read("%s is between %s and %s", &a, &b, &c)) {
            ii = Instr{3, sid.set(b), sid.set(c), {}};
        } else {
            PRINTD("stopped at: ", line.get().empty()? "<empty line>": line.get()); // support unused trailing data
            break;
            //throw EXCEPTION("error reading line", line.get());
        }
        const int aa = sid.set(a);
        if (ii.type == 1) {
            ins[aa].insert(ins[aa].begin(), ii);
            ok[aa] = true;
        } else {
            ins[aa].push_back(ii);
        }
    }
    // instruction adders
    const auto check_add_ins = [&](int a, Day7_instr i) -> bool {
        for (const auto& ii : ins[a]) {
            if (i.type == ii.type && i.b == ii.b && i.c == ii.c) {
                if (i.p != ii.p) PRINT(sid.get(a), i.type, sid.get(i.b), sid.get(i.c));
                return false;
            }
        }
        ins[a].push_back(i);
    };
    const auto check_add_ins_rev = [&](int a, Day7_instr i) -> bool {
        bool res = false;
        if (i.type == 2) {
            res |= check_add_ins(i.b, {2, a, E, -i.p});
        } else if (i.type == 3) {
            res |= check_add_ins(i.b, {4, i.c, a, {}});
            res |= check_add_ins(i.c, {4, i.b, a, {}});
        }
        return res;
    };
    const auto check_add_ins_pair = [&](int a, Day7_instr i) -> bool {
        return check_add_ins(a, i) | check_add_ins_rev(a, i);
    };

    // extract new information
    if (part == 2) {
        // add reverse instructions
        for (int a = E + 1; a <= sid.size(); ++a) {
            for (auto& ii : ins[a]) {
                check_add_ins_rev(a, ii);
            }
        }
        // expand other cases
        for (int a = E + 1; a <= sid.size(); ++a) {
            auto& l = ins[a];
            for (int i = 0; i < l.size(); ++i) {
                if (l[i].type == 2) {
                    // each A is at X from B and A is at Y from C, turns into a B at (Y - X) from C
                    for (int j = i + 1; j < l.size(); ++j) {
                        if (l[j].type == 2) {
                            const auto d = l[j].p - l[i].p;
                            check_add_ins_pair(l[i].b, {2, l[j].b, E, d});
                        }
                    }
                } else if (l[i].type == 3) {
                    // A is between A1 and A2, B is between B1 and B2, and we have relations A1-B1 and A2-B2, we can derive A-B
                    for (const auto& iib : ins[l[i].b]) {
                        if (iib.type == 2) {
                            for (const auto& iic : ins[l[i].c]) {
                                if (iic.type == 2) {
                                    for (const auto& iid : ins[iib.b]) {
                                        if (iid.type == 4 && iid.b == iic.b) {
                                            const auto d = (iib.p + iic.p) / 2;
                                            check_add_ins_pair(a, {2, iid.c, E, d});
                                            //PRINT(sid.get(a), sid.get(iid.c), d);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if (l[i].type == 4) {
                    // if A is mid of B and C and also of D and C, make B = C
                    for (int j = i + 1; j < l.size(); ++j) {
                        if (l[j].type == 4) {
                            if (l[i].b == l[j].b) {
                                check_add_ins_pair(l[i].c, {2, l[j].c, E, {0,0}});
                            } else if (l[i].c == l[j].c) {
                                check_add_ins_pair(l[i].b, {2, l[j].b, E, {0,0}});
                            }
                        }
                    }
                }
            }
        }
    }
    int target = sid.get(part == 1? "SHOVEL": "X");

    bool changed = true;
    while (!ok[target] && changed) {
        changed = false;
        //PRINT(std::count(ok.begin(), ok.end(), 1), ok[target]); getchar();
        for (int a = E + 1; a <= sid.size(); ++a) {
            if (ok[a]) continue;
            //PRINT(sid.get(a), ok[a]);
            std::optional<utils::Coord> coord;
            for (const auto& ii : ins[a]) {
                const auto& [type, b, c, p] = ii;
                //PRINT(sid.get(a), type, sid.get(b), sid.get(c), p);
                switch (type) {
                    case 2:
                        if (ok[b]) {
                            coord = p + ins[b].front().p;
                        }
                        break;
                    case 3:
                    case 4:
                        if (ok[b] && ok[c]) {
                            const auto bc = ins[b].front().p;
                            const auto cc = ins[c].front().p;
                            if (type == 3) {
                                coord = (bc + cc) / 2;
                            } else {
                                coord = cc + (cc - bc);
                            }
                        }
                        break;
                    default:
                        PRINT(sid.get(a), type, ok[a]);
                        break;
                }
            }
            if (coord) {
                ins[a].insert(ins[a].begin(), {{1, E, E, *coord}});
                //PRINT(sid.get(a), *coord);
                ok[a] = true;
                changed = true;
            }
        }
    }

    utils::Coord res = ins[target].front().p;
    printf("Res%d = %d,%d\n", part, res.i, res.j);
}
//-----------------------------------------------------------------------------
DAY(6, utils::FileReader& reader, int part) {
    if (part == 2) return;
    long long res = 0;
    std::vector<std::vector<int>> adj;
    const auto add_adj = [&adj](int a, int b) {
        if (a >= adj.size()) {
            adj.resize(a + 1);
        }
        adj[a].push_back(b);
    };
    for (auto line : reader) {
        int a = 0, b = 0;
        if (!line.read("%d-", &a)) {
            throw utils::MyException("error reading number");
        }
        while (line.read("%d", &b)) {
            add_adj(a, b);
            add_adj(b, a);
            line.read(",");
        }
    }
    int p = 1;
    while (adj[p].size() != 2) {
        p++;
    }
    std::vector<utils::Coord> crds(2030);
    utils::Coord pc{0, 0}, d{0, 1};
    int prev_m1 = 0;
    while (adj[p].size()) {
        auto& a = adj[p];
        //PRINT(pc, p, a);
        crds[p] = pc;
        for (int i : adj[p]) {
            for (int j = 0; j < adj[i].size(); ++j) {
                if (adj[i][j] == p) {
                    adj[i][j] = adj[i].back();
                    adj[i].pop_back();
                    j--;
                }
            }
        }
        int m = a[0];
        if (a.size() == 1) {
            d = d.rot90(true);
        } else {
            int m1 = a[1];
            if (adj[m1].size() < adj[m].size() || (adj[m1].size() == adj[m].size() && m == prev_m1)) {
                std::swap(m, m1);
            }
            prev_m1 = m1;
        }
        a.clear();
        pc = pc + d;
        p = m;
    }
    res = p;
    printf("Res1 = %lld\n", res);

    utils::Coord expected[3] = {{47,30}, {29,59}, {56,35}};
    // determined by experiment, could be programatically computed, but I am lazy
    auto& c = crds[2026];
    std::swap(c.i, c.j);
    c.i = 60 - c.i;
    c.j = 66 - c.j;
    printf("Res2 = %d,%d\n", c.i, c.j);
}
//-----------------------------------------------------------------------------
DAY(5, utils::FileReader& reader, int part) {
    long long res = 0;
    using Op = std::tuple<char, int, int>;
    std::vector<Op> ops;
    for (auto line : reader) {
        char buf[10];
        while (line.read(" [%[^]]]", &buf)) {
            Op op;
            if (buf[0] == '*' || buf[0] == '/') {
                op = {buf[0], buf[1] - '0', 0};
            } else if (buf[1] == '-' && buf[2] == '>') {
                op = {'>', buf[0] - '0', buf[3] - '0'};
            } else if (isdigit(buf[0])) {
                op = {'+', buf[0] - '0', 0};
            } else {
                op = {buf[0], 0, 0};
            }
            ops.push_back(op);
        }
    }
    const auto oct = [](int x) {
        int res = 0;
        for (int p10 = 1; x; p10 *= 10) {
            res += (x % 8) * p10;
            x /= 8;
        }
        return res;
    };
    const auto repl = [](int x, int a, int b) {
        int res = 0;
        if (x == 0 && a == 0) {
            return b;
        }
        for (int p10 = 1; x; p10 *= 10) {
            int d = x % 10;
            res += (d == a? b: d) * p10;
            x /= 10;
        }
        return res;
    };
    std::vector<bool> vis(10000);
    std::queue<int> q;
    q.push(0);
    vis[0] = 1;
    int but_press = 0;
    int queue_rem = 1;
    while (!q.empty()) {
        const int x = q.front();
        q.pop();
        for (const auto [op, a, b] : ops) {
            int v = 0;
            switch (op) {
                case '+' : v = x * 10 + a; break;
                case '*' : v = x * a; break;
                case '/' : v = x / a; break;
                case 'b' : v = x / 10; break;
                case 'o' : v = oct(x); break;
                case '>' : v = repl(x, a, b); break;
            }
            if (v < (part == 1? 1000: 10000) && !vis[v]) {
                q.push(v);
                res += v;
                vis[v] = 1;
            }
        }
        if (part == 1 && --queue_rem == 0) {
            queue_rem = q.size();
            if (++but_press == 3) {
                break;
            }
        }
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
DAY(4, utils::FileReader& reader, int part) {
    long long res = 0;
    const auto code_min_len = [](std::string_view s) {
        int k = 1;
        while (k < s.length()) {
            bool ok = true;
            std::string ss = std::string(s.substr(0, k));
            for (int i = 0; i < s.length() && ok; ++i) {
                if (ss[i % k] == '?') {
                    ss[i % k] = s[i];
                }
                if (s[i] != ss[i % k] && s[i] != '?' && ss[i % k] != '?') {
                    ok = false;
                }
            }
            if (ok) break;
            k++;
        }
        return k;
    };
    std::string all;
    for (auto line : reader) {
        auto s = line.get();
        if (part == 1) {
            res += code_min_len(s);
        } else {
            all += s;
        }
    }
    if (part == 2) {
        res = code_min_len(all);
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
DAY(3, utils::FileReader& reader, int part) {
    long long res = 0;
    auto [map, n, m] = reader.readMatrix();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (map[i][j] == '#') {
                if (part == 1) {
                    for (int k = 1; i + k < n && j + k < m; ++k) {
                        if (map[i + k][j + k] == '#' && map[i][j + k] == '#' &&map[i + k][j] == '#') {
                            res++;
                        }
                    }
                } else {
                    for (int ii = i + 1; ii < n; ++ii) {
                        for (int jj = j; jj < m; ++jj) {
                            if (map[ii][jj] == '#') {
                                const utils::Coord p1{i, j};
                                const utils::Coord p2{ii, jj};
                                const utils::Coord d = (p2 - p1).rot90(true);
                                const utils::Coord p3 = p1 + d;
                                const utils::Coord p4 = p2 + d;
                                if (p3.inside(n, m) && map[p3.i][p3.j] == '#' && p4.inside(n, m) && map[p4.i][p4.j] == '#') {
                                    //PRINT(p1, p2, p3, p4);
                                    res++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
DAY(2, utils::FileReader& reader, int part) {
    long long res = 0;
    std::unordered_map<char, int> chrs = {{'r',0}, {'o',1}, {'y',2}, {'g',3}, {'b',4}, {'v',5}};
    reader.nextLine();
    std::string line = std::string(reader.getLine().get());
    const auto ddd = [](int x) { return x? x: 6; };
    if (part == 2) {
        std::sort(line.begin(), line.end(), [&](char a, char b) { return ddd(chrs[a]) > ddd(chrs[b]); });
    }
    int p = 0;
    for (char c : line) {
        const int d = (chrs[c] - p + 6) % 6;
        res += ddd(d);
        p = chrs[c];
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
DAY(1, utils::FileReader& reader, int part) {
    long long res = 1;
    std::vector<std::pair<int, int>> m(1000);
    for (int i = 0; i < 1000; ++i) {
        m[i].second = i;
    }
    for (auto line : reader) {
        int a = 0;
        if (!line.read("%d", &a)) {
            throw utils::MyException("error reading number");
        }
        m[a].first++;
    }
    std::sort(m.begin(), m.end(), std::greater<std::pair<int, int>>());
    int offset = 0;
    if (part == 2) {
        const auto it = std::find_if(m.rbegin(), m.rend(), [](const auto& p) { return p.first != 0; });
        offset = std::distance(it, m.rend()) - 3;
    }
    for (int i = 0; i < 3; ++i) {
        res *= m[offset + i].second;
    }
    printf("Res%d = %lld\n", part, res);
}
//-----------------------------------------------------------------------------
