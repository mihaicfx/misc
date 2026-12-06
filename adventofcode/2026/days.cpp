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
#include <cstdint>
#include <unordered_set>
#include <unordered_map>
#include <thread>

//-----------------------------------------------------------------------------
DAY(7, utils::FileReader& reader, int part) {
    long long res = 0;
    for (auto line : reader) {
        int a = 0;
        if (!line.read("%d", &a)) {
            throw utils::MyException("error reading number");
        }
    }
    printf("Res%d = %lld\n", part, res);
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
    auto [map, n, m] = reader.allLines();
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
