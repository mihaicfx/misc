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
DAY(4, utils::FileReader& reader, int part) {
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
