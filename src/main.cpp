#include <bits/stdc++.h>
#include "grid.hpp"
using namespace std;

bool load_grid(const string& path, Grid& G){
    ifstream fin(path);
    if(!fin) return false;
    string line;
    G.g.clear();
    while(getline(fin, line)){
        if(!line.empty() && line.back() == '\r') line.pop_back();
        G.g.push_back(line);
    }
    if(G.g.empty()) return false;
    G.H = (int)G.g.size();
    G.W = (int)G.g[0].size();
    return true;
}
vector<pair<int,int>> bfs_path(const Grid& G, pair<int,int> s, pair<int,int> t, int& expanded) {
    vector<vector<int>> dist(G.H, vector<int>(G.W, -1));
    vector<vector<pair<int,int>>> parent(G.H, vector<pair<int,int>>(G.W, {-1,-1}));
    queue<pair<int,int>> q;

    if (!G.free(s.first, s.second) || !G.free(t.first, t.second)) return {};

    dist[s.first][s.second] = 0;
    q.push(s);
    expanded = 0;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        expanded++;
        if (make_pair(r, c) == t) break;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (G.free(nr, nc) && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                parent[nr][nc] = {r, c};
                q.push({nr, nc});
            }
        }
    }

    if (dist[t.first][t.second] == -1) return {}; // No path

    vector<pair<int,int>> path;
    for (pair<int,int> cur = t; cur != make_pair(-1, -1); cur = parent[cur.first][cur.second])
        path.push_back(cur);
    reverse(path.begin(), path.end());
    return path;
}

// --- DFS helper (for comparison only) ---
int dfs_count_rec(const Grid& G, pair<int,int> u, pair<int,int> t, vector<vector<int>>& vis) {
    if (u == t) return 1;
    vis[u.first][u.second] = 1;
    int cnt = 1;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int k = 0; k < 4; k++) {
        int nr = u.first + dr[k], nc = u.second + dc[k];
        if (G.free(nr, nc) && !vis[nr][nc])
            cnt += dfs_count_rec(G, {nr, nc}, t, vis);
    }
    return cnt;
}

int dfs_expand_count(const Grid& G, pair<int,int> s, pair<int,int> t) {
    if (!G.free(s.first, s.second) || !G.free(t.first, t.second)) return 0;
    vector<vector<int>> vis(G.H, vector<int>(G.W, 0));
    return dfs_count_rec(G, s, t, vis);
}

// --- CLI + Run ---
static pair<int,int> parse_pair(const string& s) {
    auto p = s.find(',');
    if (p == string::npos) return {-1, -1};
    return {stoi(s.substr(0, p)), stoi(s.substr(p + 1))};
}

int main(int argc, char** argv) {
    string gridPath;
    pair<int,int> start{-1, -1}, goal{-1, -1};
    bool compare = false;

    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "--grid" && i + 1 < argc) gridPath = argv[++i];
        else if (a == "--start" && i + 1 < argc) start = parse_pair(argv[++i]);
        else if (a == "--goal" && i + 1 < argc) goal = parse_pair(argv[++i]);
        else if (a == "--compare-dfs") compare = true;
    }

    if (gridPath.empty() || start.first < 0 || goal.first < 0) {
        cerr << "Usage: wavefront --grid <path> --start r,c --goal r,c [--compare-dfs]\n";
        return 1;
    }

    Grid G;
    if (!load_grid(gridPath, G)) {
        cerr << "Error loading grid file.\n";
        return 2;
    }

    int expanded = 0;
    auto path = bfs_path(G, start, goal, expanded);

    if (path.empty()) {
        cout << "No path found.\n";
        return 0;
    }

    cout << "BFS path length: " << path.size() - 1 << "\n";
    cout << "BFS nodes expanded: " << expanded << "\n";

    if (compare) {
        int dfsNodes = dfs_expand_count(G, start, goal);
        cout << "DFS nodes visited (not necessarily optimal): " << dfsNodes << "\n";
    }

    // Show grid with path
    vector<string> vis = G.g;
    for (auto [r, c] : path)
        if (vis[r][c] == '.') vis[r][c] = 'o';
    vis[start.first][start.second] = 'S';
    vis[goal.first][goal.second] = 'T';

    for (auto& row : vis)
        cout << row << "\n";

    return 0;
}