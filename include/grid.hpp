#pragma
#include <vector>
#include <string> 
#include <utility>


struct Grid {
    int H =0, W=0;
    std::vector<std::string> g;
    bool in(int r, int c) const { return r>= 0&& c>= 0 && r<H && c< W;}
    bool free(int r, int c) const { return in(r,c) && g[r][c] != '#';}
};

bool load_grid(const std:: string & path, Grid& G);
std::vector<std::pair<int,int>> bfs_path(const Grid& G, std::pair<int,int> s, std::pair<int,int> t, int& expanded);
int dfs_expand_count(const Grid& G, std::pair<int,int> s, std::pair<int,int> t);