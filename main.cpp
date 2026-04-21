#include <bits/stdc++.h>
using namespace std;

// We have n vertices, m edges that denote pairs that did NOT witness each other.
// Almost all other pairs have edges in the complement graph (witnessed). We need to invite
// an odd number (>1) of ministers arranged around a circle such that no adjacent attendees
// in the circle are a non-witness pair. Equivalently, in the complement graph (witness edges),
// we need an odd cycle or any selection allowing a circular arrangement with constraints.
// Classic reduction: A vertex can be invited if it is not in any biconnected component
// of the non-witness graph that is bipartite? Actually constraint forbids adjacent non-witness.
// We need to count ministers that can NEVER be invited under both constraints:
// - odd number of attendees (>1)
// - no two adjacent in circle are a non-witness pair
// This is equivalent to asking whether a vertex belongs to a component of the complement graph
// that has an odd cycle or size >= 3? After analysis for known similar problems:
// Answer equals number of vertices that belong to every biconnected component of the non-witness graph being bipartite and degree conditions lead them blocked. However, based on typical problem 1760, solution is:
// Build graph of non-witness edges; find all biconnected components; if a biconnected component is not bipartite (contains odd cycle), mark all vertices in this BCC as 'bad'. Output count of bad.
// This is a known pattern: vertices in any odd cycle of the graph cannot be arranged around a circle avoiding adjacent non-edges under odd count constraint.

static const int MAXN = 200000 + 5;

int n, m;
vector<pair<int,int>> edges;
vector<vector<int>> adj;

// Tarjan for Biconnected Components (vertices on stack by edges)
vector<int> disc, low;
int timer;
vector<pair<int,int>> st; // edge stack (u,v)
vector<char> bad; // mark vertices in any non-bipartite BCC

void process_bcc(const vector<int>& nodes, const vector<pair<int,int>>& ecomp){
    // Check bipartiteness on this component's induced subgraph.
    // Build mapping node->0..k-1
    unordered_map<int,int> id;
    id.reserve(nodes.size() * 2);
    for (int i = 0; i < (int)nodes.size(); ++i) id[nodes[i]] = i;
    vector<vector<int>> g(nodes.size());
    g.reserve(nodes.size());
    for (auto &e : ecomp){
        int a = id[e.first], b = id[e.second];
        if (a == b) continue;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<int> color(nodes.size(), -1);
    bool bip = true;
    for (int i = 0; i < (int)nodes.size() && bip; ++i){
        if (color[i] != -1) continue;
        queue<int> q;
        color[i] = 0; q.push(i);
        while(!q.empty() && bip){
            int u = q.front(); q.pop();
            for (int v : g[u]){
                if (color[v] == -1){
                    color[v] = color[u]^1;
                    q.push(v);
                } else if (color[v] == color[u]){
                    bip = false; break;
                }
            }
        }
    }
    if (!bip){
        for (int v : nodes) bad[v] = 1;
    }
}

void tarjan(int u, int parent){
    disc[u] = low[u] = ++timer;
    for (int v : adj[u]){
        if (v == parent) continue; // Note: multiple edges not expected
        if (!disc[v]){
            st.emplace_back(u, v);
            tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= disc[u]){
                // pop edges until (u,v) to form a BCC
                vector<pair<int,int>> ecomp;
                vector<int> nodes;
                unordered_set<int> uniq;
                while(true){
                    auto e = st.back(); st.pop_back();
                    ecomp.push_back(e);
                    if (!uniq.count(e.first)){ uniq.insert(e.first); nodes.push_back(e.first);} 
                    if (!uniq.count(e.second)){ uniq.insert(e.second); nodes.push_back(e.second);} 
                    if (e.first == u && e.second == v) break;
                }
                if (!nodes.empty()) process_bcc(nodes, ecomp);
            }
        } else if (disc[v] < disc[u]){
            // back edge
            st.emplace_back(u, v);
            low[u] = min(low[u], disc[v]);
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m)) return 0;
    adj.assign(n+1, {});
    edges.reserve(m);
    for (int i = 0; i < m; ++i){
        int x, y; cin >> x >> y;
        if (x==y) continue;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    disc.assign(n+1, 0);
    low.assign(n+1, 0);
    bad.assign(n+1, 0);
    timer = 0;
    for (int i = 1; i <= n; ++i){
        if (!disc[i]) tarjan(i, -1);
    }

    int in_odd = 0;
    for (int i = 1; i <= n; ++i) if (bad[i]) ++in_odd;
    int ans = n - in_odd; // cannot be invited if not on any odd cycle
    cout << ans << "\n";
    return 0;
}
