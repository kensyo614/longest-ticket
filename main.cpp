#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#endif

using namespace std;

struct Edge {
    int to;
    double dist;
    int lineNo;
};

vector<vector<Edge>> graph;
vector<long long> stationIds;

vector<bool> visited;
vector<bool> usedLine;
vector<int> route;
int start;

double best = -1;
vector<int> bestRoute;

void update(double total, bool backToStart) {
    if (total <= best) return;
    best = total;
    bestRoute = route;
    if (backToStart) bestRoute.push_back(start);
}

double upperBound(int current) {
    double sum = 0;
    for (int v = 0; v < (int)graph.size(); ++v) {
        bool isEnd = (v == current || v == start);
        if (visited[v] && !isEnd) continue;

        int limit = isEnd ? 1 : 2;
        for (const Edge& e : graph[v]) {
            if (usedLine[e.lineNo]) continue;
            if (visited[e.to] && e.to != current && e.to != start) continue;
            sum += e.dist;
            if (--limit == 0) break;
        }
    }
    return sum / 2;
}

void dfs(int current, double total) {
    update(total, false);

    if (current != start && total + upperBound(current) <= best) return;

    for (const Edge& e : graph[current]) {
        if (usedLine[e.lineNo]) continue;

        if (e.to == start) {
            update(total + e.dist, true);
            continue;
        }
        if (visited[e.to]) continue;

        visited[e.to] = true;
        usedLine[e.lineNo] = true;
        route.push_back(e.to);

        dfs(e.to, total + e.dist);

        route.pop_back();
        usedLine[e.lineNo] = false;
        visited[e.to] = false;
    }
}

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_BINARY);
#endif

    map<long long, int> indexOf;
    auto toIndex = [&](long long id) {
        auto it = indexOf.find(id);
        if (it != indexOf.end()) return it->second;
        int index = static_cast<int>(stationIds.size());
        indexOf[id] = index;
        stationIds.push_back(id);
        graph.emplace_back();
        return index;
    };

    string line;
    int lineNo = 0;
    for (int row = 1; getline(cin, line); ++row) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;

        for (char& c : line) {
            if (c == ',') c = ' ';
        }
        istringstream in(line);
        long long a, b;
        double dist;
        string extra;
        if (!(in >> a >> b >> dist) || a <= 0 || b <= 0 || dist < 0 || (in >> extra)) {
            cerr << "エラー: " << row << "行目の形式が正しくありません\n";
            return 1;
        }

        int from = toIndex(a), to = toIndex(b);
        graph[from].push_back({to, dist, lineNo});
        if (from != to) graph[to].push_back({from, dist, lineNo});
        ++lineNo;
    }

    for (auto& edges : graph) {
        sort(edges.begin(), edges.end(),
             [](const Edge& x, const Edge& y) { return x.dist > y.dist; });
    }

    visited.assign(stationIds.size(), false);
    usedLine.assign(lineNo, false);
    for (start = 0; start < static_cast<int>(stationIds.size()); ++start) {
        visited[start] = true;
        route = {start};
        dfs(start, 0);
        visited[start] = false;
    }

    for (int v : bestRoute) cout << stationIds[v] << "\r\n";
    return 0;
}
