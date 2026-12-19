#include <bits/stdc++.h>
using namespace std;

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"
#define BLUE    "\033[34m"

const int INF = INT_MAX / 2;

struct Edge {
    int u, v, w;
    Edge() : u(0), v(0), w(0) {}
    Edge(int a, int b, int c) : u(a), v(b), w(c) {}
    bool operator<(const Edge& e) const { return w < e.w; }
};

struct NodeInfo {
    string name;
    string zone;
    int priority;
    bool isWarehouse;
    NodeInfo() : name(""), zone(""), priority(0), isWarehouse(false) {}
    NodeInfo(string n, string z, int p, bool wh)
        : name(n), zone(z), priority(p), isWarehouse(wh) {}
};

struct DeliveryOrder {
    int id;
    string customerName;
    int sourceNode;
    int destNode;
    int weight;
    string status;
    int urgency;
    DeliveryOrder(int i, string c, int s, int d, int wt, int u)
        : id(i), customerName(c), sourceNode(s), destNode(d),
          weight(wt), status("Pending"), urgency(u) {}
};

bool orderSortCmp(const DeliveryOrder& a, const DeliveryOrder& b) {
    return a.urgency > b.urgency;
}

struct RouteResult {
    vector<int> path;
    int totalCost;
    string algorithmUsed;
    double timeTaken;
    RouteResult() : totalCost(0), timeTaken(0.0) {}
};

class DSU {
public:
    vector<int> parent, rnk;
    DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        if (rnk[ra] < rnk[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rnk[ra] == rnk[rb]) rnk[ra]++;
        return true;
    }
    bool connected(int a, int b) { return find(a) == find(b); }
};

class Graph {
public:
    int V;
    vector<NodeInfo> nodes;
    vector<vector<pair<int,int> > > adjList;
    vector<vector<int> > adjMatrix;
    vector<Edge> edgeList;
    int totalEdges;

    Graph(int v) : V(v), totalEdges(0) {
        nodes.resize(V);
        adjList.assign(V, vector<pair<int,int> >());
        adjMatrix.assign(V, vector<int>(V, INF));
        for (int i = 0; i < V; i++) adjMatrix[i][i] = 0;
    }

    void setNode(int i, string name, string zone, int priority, bool isWH) {
        nodes[i] = NodeInfo(name, zone, priority, isWH);
    }

    void addEdge(int u, int v, int w) {
        adjList[u].push_back(make_pair(v, w));
        adjList[v].push_back(make_pair(u, w));
        adjMatrix[u][v] = min(adjMatrix[u][v], w);
        adjMatrix[v][u] = min(adjMatrix[v][u], w);
        edgeList.push_back(Edge(u, v, w));
        totalEdges++;
    }

    void displayNetwork() {
        cout << BOLD << CYAN;
        cout << "\n+==============================================+\n";
        cout << "|         DELIVERY NETWORK TOPOLOGY           |\n";
        cout << "+==============================================+\n" << RESET;
        cout << "\n  Total Nodes : " << V << "\n";
        cout << "  Total Edges : " << totalEdges << "\n\n";
        cout << BOLD << setw(5) << "ID" << setw(16) << "Name"
             << setw(14) << "Zone" << setw(10) << "Priority"
             << setw(12) << "Type" << "\n" << RESET;
        cout << "  " << string(55, '-') << "\n";
        for (int i = 0; i < V; i++) {
            cout << setw(5)  << i
                 << setw(16) << nodes[i].name
                 << setw(14) << nodes[i].zone
                 << setw(10) << nodes[i].priority
                 << setw(12) << (nodes[i].isWarehouse ? "Warehouse" : "DeliveryPt")
                 << "\n";
        }
        cout << "\n";
    }

    void displayAdjList() {
        cout << BOLD << GREEN << "\n  Adjacency List:\n" << RESET;
        for (int u = 0; u < V; u++) {
            cout << "  [" << u << "] " << setw(14) << left << nodes[u].name << " --> ";
            for (int i = 0; i < (int)adjList[u].size(); i++) {
                int vv = adjList[u][i].first;
                int ww = adjList[u][i].second;
                cout << nodes[vv].name << "(" << ww << "km) ";
            }
            cout << "\n";
        }
        cout << right << "\n";
    }

    void displayMatrix() {
        cout << BOLD << YELLOW << "\n  Distance Matrix:\n" << RESET;
        cout << setw(14) << " ";
        for (int i = 0; i < V; i++)
            cout << setw(11) << nodes[i].name.substr(0, 9);
        cout << "\n";
        for (int i = 0; i < V; i++) {
            cout << setw(14) << nodes[i].name.substr(0, 12);
            for (int j = 0; j < V; j++) {
                if (adjMatrix[i][j] == INF) cout << setw(11) << "INF";
                else cout << setw(11) << adjMatrix[i][j];
            }
            cout << "\n";
        }
        cout << "\n";
    }

    void displayEdgeList() {
        cout << BOLD << MAGENTA << "\n  Edge List:\n" << RESET;
        cout << "  " << setw(16) << "From" << setw(16) << "To" << setw(10) << "Weight\n";
        cout << "  " << string(42, '-') << "\n";
        for (int i = 0; i < (int)edgeList.size(); i++) {
            cout << "  " << setw(16) << nodes[edgeList[i].u].name
                         << setw(16) << nodes[edgeList[i].v].name
                         << setw(10) << edgeList[i].w << " km\n";
        }
        cout << "\n";
    }

    int getDegree(int u) { return (int)adjList[u].size(); }

    bool isConnected() {
        vector<bool> visited(V, false);
        queue<int> q;
        q.push(0); visited[0] = true;
        int cnt = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int i = 0; i < (int)adjList[u].size(); i++) {
                int vv = adjList[u][i].first;
                if (!visited[vv]) { visited[vv] = true; q.push(vv); cnt++; }
            }
        }
        return cnt == V;
    }

    void displayGraphStats() {
        cout << BOLD << BLUE << "\n  Graph Statistics:\n" << RESET;
        cout << "  Vertices       : " << V << "\n";
        cout << "  Edges          : " << totalEdges << "\n";
        cout << "  Connected      : " << (isConnected() ? "Yes" : "No") << "\n";
        int maxDeg = 0, minDeg = INT_MAX;
        for (int i = 0; i < V; i++) {
            maxDeg = max(maxDeg, getDegree(i));
            minDeg = min(minDeg, getDegree(i));
        }
        cout << "  Max Degree     : " << maxDeg << "\n";
        cout << "  Min Degree     : " << minDeg << "\n";
        double density = (2.0 * totalEdges) / ((double)V * (V - 1));
        cout << fixed << setprecision(4);
        cout << "  Graph Density  : " << density << "\n\n";
    }
};

class GraphTraversal {
private:
    Graph& g;

    void dfsRec(int u, vector<bool>& visited, vector<int>& order) {
        visited[u] = true;
        order.push_back(u);
        for (int i = 0; i < (int)g.adjList[u].size(); i++) {
            int vv = g.adjList[u][i].first;
            if (!visited[vv]) dfsRec(vv, visited, order);
        }
    }

public:
    GraphTraversal(Graph& graph) : g(graph) {}

    vector<int> bfs(int src) {
        vector<bool> visited(g.V, false);
        vector<int> order;
        queue<int> q;
        visited[src] = true;
        q.push(src);
        cout << BOLD << BLUE << "\n  BFS Traversal from " << g.nodes[src].name << ":\n" << RESET;
        int level = 0;
        while (!q.empty()) {
            int sz = (int)q.size();
            cout << "  Level " << level++ << " : ";
            while (sz--) {
                int u = q.front(); q.pop();
                order.push_back(u);
                cout << GREEN << g.nodes[u].name << RESET << " ";
                for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                    int vv = g.adjList[u][i].first;
                    if (!visited[vv]) { visited[vv] = true; q.push(vv); }
                }
            }
            cout << "\n";
        }
        cout << YELLOW << "  Time: O(V+E)  Space: O(V)\n" << RESET;
        return order;
    }

    vector<int> dfs(int src) {
        vector<bool> visited(g.V, false);
        vector<int> order;
        cout << BOLD << CYAN << "\n  DFS Traversal from " << g.nodes[src].name << ":\n" << RESET;
        dfsRec(src, visited, order);
        cout << "  Order: ";
        for (int i = 0; i < (int)order.size(); i++)
            cout << GREEN << g.nodes[order[i]].name << RESET << " ";
        cout << "\n";
        cout << YELLOW << "  Time: O(V+E)  Space: O(V)\n" << RESET;
        return order;
    }

    vector<int> dfsIterative(int src) {
        vector<bool> visited(g.V, false);
        vector<int> order;
        stack<int> st;
        st.push(src);
        cout << BOLD << MAGENTA << "\n  DFS Iterative from " << g.nodes[src].name << ":\n" << RESET;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (visited[u]) continue;
            visited[u] = true;
            order.push_back(u);
            cout << GREEN << g.nodes[u].name << RESET << " ";
            for (int i = (int)g.adjList[u].size() - 1; i >= 0; i--) {
                int vv = g.adjList[u][i].first;
                if (!visited[vv]) st.push(vv);
            }
        }
        cout << "\n";
        cout << YELLOW << "  Time: O(V+E)  Space: O(V)\n" << RESET;
        return order;
    }

    void topologicalSort() {
        vector<int> inDeg(g.V, 0);
        for (int u = 0; u < g.V; u++)
            for (int i = 0; i < (int)g.adjList[u].size(); i++)
                inDeg[g.adjList[u][i].first]++;
        queue<int> q;
        for (int i = 0; i < g.V; i++) if (inDeg[i] == 0) q.push(i);
        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                int vv = g.adjList[u][i].first;
                if (--inDeg[vv] == 0) q.push(vv);
            }
        }
        cout << BOLD << GREEN << "\n  Topological Order:\n" << RESET;
        for (int i = 0; i < (int)order.size(); i++)
            cout << "  " << g.nodes[order[i]].name << "\n";
    }
};

class RouteOptimizer {
private:
    Graph& g;

    void printPath(vector<int>& parent, int dest) {
        if (parent[dest] == -1) { cout << g.nodes[dest].name; return; }
        printPath(parent, parent[dest]);
        cout << " -> " << g.nodes[dest].name;
    }

public:
    RouteOptimizer(Graph& graph) : g(graph) {}

    RouteResult dijkstra(int src) {
        RouteResult res;
        res.algorithmUsed = "Dijkstra";
        auto t1 = chrono::high_resolution_clock::now();
        vector<int> dist(g.V, INF), parent(g.V, -1);
        vector<bool> visited(g.V, false);
        dist[src] = 0;
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        pq.push(make_pair(0, src));
        while (!pq.empty()) {
            pair<int,int> top = pq.top(); pq.pop();
            int d = top.first, u = top.second;
            if (visited[u]) continue;
            visited[u] = true;
            for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                int v = g.adjList[u][i].first;
                int w = g.adjList[u][i].second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }
        auto t2 = chrono::high_resolution_clock::now();
        res.timeTaken = chrono::duration<double, milli>(t2 - t1).count();
        cout << BOLD << GREEN;
        cout << "\n+==========================================+\n";
        cout << "|    DIJKSTRA'S ALGORITHM  (Greedy)        |\n";
        cout << "+==========================================+\n" << RESET;
        cout << "  Source: " << g.nodes[src].name << "\n\n";
        cout << BOLD << setw(18) << left << "Destination"
             << setw(10) << "Distance" << "Path\n" << RESET;
        cout << "  " << string(60, '-') << "\n";
        for (int i = 0; i < g.V; i++) {
            cout << setw(18) << left << g.nodes[i].name;
            if (dist[i] == INF) cout << setw(10) << "INF" << "Unreachable\n";
            else { cout << setw(10) << dist[i]; printPath(parent, i); cout << "\n"; }
        }
        res.totalCost = *min_element(dist.begin(), dist.end());
        cout << YELLOW << "\n  Time: O((V+E)logV)  Space: O(V)  Ran: "
             << fixed << setprecision(4) << res.timeTaken << "ms\n" << RESET;
        return res;
    }

    RouteResult bellmanFord(int src) {
        RouteResult res;
        res.algorithmUsed = "Bellman-Ford";
        auto t1 = chrono::high_resolution_clock::now();
        vector<int> dist(g.V, INF), parent(g.V, -1);
        dist[src] = 0;
        for (int iter = 1; iter <= g.V - 1; iter++) {
            bool updated = false;
            for (int u = 0; u < g.V; u++) {
                if (dist[u] == INF) continue;
                for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                    int v = g.adjList[u][i].first;
                    int w = g.adjList[u][i].second;
                    if (dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        parent[v] = u;
                        updated = true;
                    }
                }
            }
            if (!updated) break;
        }
        bool negCycle = false;
        for (int u = 0; u < g.V; u++) {
            if (dist[u] == INF) continue;
            for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                int v = g.adjList[u][i].first;
                int w = g.adjList[u][i].second;
                if (dist[u] + w < dist[v]) { negCycle = true; break; }
            }
        }
        auto t2 = chrono::high_resolution_clock::now();
        res.timeTaken = chrono::duration<double, milli>(t2 - t1).count();
        cout << BOLD << BLUE;
        cout << "\n+==========================================+\n";
        cout << "|   BELLMAN-FORD ALGORITHM  (DP)           |\n";
        cout << "+==========================================+\n" << RESET;
        if (negCycle) { cout << RED << "  Negative cycle detected!\n" << RESET; return res; }
        cout << "  Source: " << g.nodes[src].name << "\n\n";
        cout << BOLD << setw(18) << left << "Destination"
             << setw(10) << "Distance" << "Path\n" << RESET;
        cout << "  " << string(60, '-') << "\n";
        for (int i = 0; i < g.V; i++) {
            cout << setw(18) << left << g.nodes[i].name;
            if (dist[i] == INF) cout << setw(10) << "INF" << "Unreachable\n";
            else { cout << setw(10) << dist[i]; printPath(parent, i); cout << "\n"; }
        }
        cout << YELLOW << "\n  Time: O(V*E)  Space: O(V)  Ran: "
             << fixed << setprecision(4) << res.timeTaken << "ms\n" << RESET;
        return res;
    }

    void floydWarshall() {
        auto t1 = chrono::high_resolution_clock::now();
        int n = g.V;
        vector<vector<int> > dist = g.adjMatrix;
        vector<vector<int> > nxt(n, vector<int>(n, -1));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j && dist[i][j] != INF) nxt[i][j] = j;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] == INF || dist[k][j] == INF) continue;
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        nxt[i][j]  = nxt[i][k];
                    }
                }
        auto t2 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t2 - t1).count();
        cout << BOLD << MAGENTA;
        cout << "\n+==========================================+\n";
        cout << "|   FLOYD-WARSHALL (All-Pairs DP)          |\n";
        cout << "+==========================================+\n" << RESET;
        cout << "\n  All-Pairs Shortest Distance Matrix:\n\n";
        cout << setw(14) << " ";
        for (int i = 0; i < n; i++) cout << setw(11) << g.nodes[i].name.substr(0, 9);
        cout << "\n";
        for (int i = 0; i < n; i++) {
            cout << setw(14) << g.nodes[i].name.substr(0, 12);
            for (int j = 0; j < n; j++) {
                if (dist[i][j] == INF) cout << setw(11) << "INF";
                else cout << setw(11) << dist[i][j];
            }
            cout << "\n";
        }
        cout << "\n  Paths from " << g.nodes[0].name << ":\n";
        for (int j = 1; j < n; j++) {
            cout << "  -> " << g.nodes[j].name << " (dist=" << dist[0][j] << "): ";
            if (dist[0][j] == INF) { cout << "Unreachable\n"; continue; }
            int cur = 0;
            while (cur != j) { cout << g.nodes[cur].name << " -> "; cur = nxt[cur][j]; }
            cout << g.nodes[j].name << "\n";
        }
        cout << YELLOW << "\n  Time: O(V^3)  Space: O(V^2)  Ran: "
             << fixed << setprecision(4) << ms << "ms\n" << RESET;
    }

    pair<int,int> findEccentricity(int src) {
        vector<int> dist(g.V, INF);
        dist[src] = 0;
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        pq.push(make_pair(0, src));
        while (!pq.empty()) {
            pair<int,int> top = pq.top(); pq.pop();
            int d = top.first, u = top.second;
            if (d > dist[u]) continue;
            for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                int v = g.adjList[u][i].first;
                int w = g.adjList[u][i].second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }
        int ecc = 0, far = src;
        for (int i = 0; i < g.V; i++)
            if (dist[i] != INF && dist[i] > ecc) { ecc = dist[i]; far = i; }
        return make_pair(ecc, far);
    }

    void analyzeGraphCenter() {
        cout << BOLD << CYAN << "\n  Graph Center & Eccentricity Analysis:\n" << RESET;
        cout << "  " << setw(16) << "Node" << setw(14) << "Eccentricity" << setw(16) << "Farthest\n";
        cout << "  " << string(46, '-') << "\n";
        int minEcc = INF, center = 0;
        for (int i = 0; i < g.V; i++) {
            pair<int,int> ep = findEccentricity(i);
            int ecc = ep.first, far = ep.second;
            cout << "  " << setw(16) << g.nodes[i].name
                         << setw(14) << ecc
                         << setw(16) << g.nodes[far].name << "\n";
            if (ecc < minEcc) { minEcc = ecc; center = i; }
        }
        cout << GREEN << "\n  Graph Center: " << g.nodes[center].name
             << "  (eccentricity=" << minEcc << ")\n" << RESET;
    }
};

class MSTBuilder {
private:
    Graph& g;
public:
    MSTBuilder(Graph& graph) : g(graph) {}

    int primMST() {
        auto t1 = chrono::high_resolution_clock::now();
        int n = g.V;
        vector<int> key(n, INF), par(n, -1);
        vector<bool> inMST(n, false);
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        key[0] = 0;
        pq.push(make_pair(0, 0));
        int total = 0;
        while (!pq.empty()) {
            pair<int,int> top = pq.top(); pq.pop();
            int k = top.first, u = top.second;
            if (inMST[u]) continue;
            inMST[u] = true;
            if (par[u] != -1) total += k;
            for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                int v = g.adjList[u][i].first;
                int w = g.adjList[u][i].second;
                if (!inMST[v] && w < key[v]) {
                    key[v] = w; par[v] = u;
                    pq.push(make_pair(w, v));
                }
            }
        }
        auto t2 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t2 - t1).count();
        cout << BOLD << GREEN;
        cout << "\n+==========================================+\n";
        cout << "|     PRIM'S MST ALGORITHM (Greedy)        |\n";
        cout << "+==========================================+\n" << RESET;
        cout << "\n  " << setw(16) << "From" << setw(16) << "To" << setw(10) << "Weight\n";
        cout << "  " << string(42, '-') << "\n";
        for (int i = 1; i < n; i++) {
            if (par[i] != -1)
                cout << "  " << setw(16) << g.nodes[par[i]].name
                              << setw(16) << g.nodes[i].name
                              << setw(10) << g.adjMatrix[par[i]][i] << " km\n";
        }
        cout << "\n  Total MST Cost: " << BOLD << total << " km" << RESET << "\n";
        cout << YELLOW << "  Time: O((V+E)logV)  Ran: " << fixed << setprecision(4)
             << ms << "ms\n" << RESET;
        return total;
    }

    int kruskalMST() {
        auto t1 = chrono::high_resolution_clock::now();
        int n = g.V;
        DSU dsu(n);
        vector<Edge> edges = g.edgeList;
        sort(edges.begin(), edges.end());
        int total = 0, added = 0;
        cout << BOLD << CYAN;
        cout << "\n+==========================================+\n";
        cout << "|   KRUSKAL'S MST ALGORITHM (Greedy+DSU)  |\n";
        cout << "+==========================================+\n" << RESET;
        cout << "\n  " << setw(16) << "From" << setw(16) << "To" << setw(10) << "Weight\n";
        cout << "  " << string(42, '-') << "\n";
        for (int i = 0; i < (int)edges.size(); i++) {
            if (added == n - 1) break;
            if (dsu.unite(edges[i].u, edges[i].v)) {
                cout << "  " << setw(16) << g.nodes[edges[i].u].name
                              << setw(16) << g.nodes[edges[i].v].name
                              << setw(10) << edges[i].w << " km\n";
                total += edges[i].w;
                added++;
            }
        }
        auto t2 = chrono::high_resolution_clock::now();
        double ms = chrono::duration<double, milli>(t2 - t1).count();
        cout << "\n  Total MST Cost: " << BOLD << total << " km" << RESET << "\n";
        cout << YELLOW << "  Time: O(ElogE)  Ran: " << fixed << setprecision(4)
             << ms << "ms\n" << RESET;
        return total;
    }

    void compareMST() {
        cout << BOLD << YELLOW << "\n  MST Comparison:\n" << RESET;
        int p = primMST();
        int k = kruskalMST();
        cout << "\n  Prim's    = " << p << " km\n";
        cout << "  Kruskal's = " << k << " km\n";
        cout << (p == k ? GREEN : RED)
             << "  Results " << (p == k ? "MATCH" : "DIFFER") << RESET << "\n";
    }
};

class TSPOptimizer {
private:
    Graph& g;
    mutable int btBest;
    mutable vector<int> btPath;

    void printRoute(const vector<int>& path) {
        for (int i = 0; i < (int)path.size(); i++) {
            cout << g.nodes[path[i]].name;
            if (i + 1 < (int)path.size()) cout << " -> ";
        }
    }

    void btSolve(int cur, int start, int cost,
                 vector<bool>& vis, vector<int>& path) const {
        if ((int)path.size() == g.V) {
            if (g.adjMatrix[cur][start] == INF) return;
            int total = cost + g.adjMatrix[cur][start];
            if (total < btBest) {
                btBest = total;
                btPath = path;
                btPath.push_back(start);
            }
            return;
        }
        for (int v = 0; v < g.V; v++) {
            if (vis[v] || g.adjMatrix[cur][v] == INF) continue;
            if (cost + g.adjMatrix[cur][v] >= btBest) continue;
            vis[v] = true;
            path.push_back(v);
            btSolve(v, start, cost + g.adjMatrix[cur][v], vis, path);
            path.pop_back();
            vis[v] = false;
        }
    }

public:
    TSPOptimizer(Graph& graph) : g(graph), btBest(INF) {}

    RouteResult heldKarpTSP(int start = 0) {
        RouteResult res;
        res.algorithmUsed = "Held-Karp DP";
        int n = g.V;
        auto t1 = chrono::high_resolution_clock::now();
        cout << BOLD << MAGENTA;
        cout << "\n+==========================================+\n";
        cout << "|   TSP - HELD-KARP BITMASK DP (Exact)    |\n";
        cout << "+==========================================+\n" << RESET;
        if (n > 20) { cout << RED << "  n>20 not supported.\n" << RESET; return res; }
        int FULL = (1 << n) - 1;
        vector<vector<int> > dp(1 << n, vector<int>(n, INF));
        vector<vector<int> > par(1 << n, vector<int>(n, -1));
        dp[1 << start][start] = 0;
        for (int mask = 0; mask <= FULL; mask++) {
            for (int u = 0; u < n; u++) {
                if (!(mask & (1 << u)) || dp[mask][u] == INF) continue;
                for (int v = 0; v < n; v++) {
                    if ((mask & (1 << v)) || g.adjMatrix[u][v] == INF) continue;
                    int nm = mask | (1 << v);
                    int nc = dp[mask][u] + g.adjMatrix[u][v];
                    if (nc < dp[nm][v]) { dp[nm][v] = nc; par[nm][v] = u; }
                }
            }
        }
        int best = INF, last = -1;
        for (int u = 0; u < n; u++) {
            if (u == start || dp[FULL][u] == INF || g.adjMatrix[u][start] == INF) continue;
            int t = dp[FULL][u] + g.adjMatrix[u][start];
            if (t < best) { best = t; last = u; }
        }
        auto t2 = chrono::high_resolution_clock::now();
        res.timeTaken = chrono::duration<double, milli>(t2 - t1).count();
        if (last == -1) { cout << RED << "  No Hamiltonian circuit.\n" << RESET; return res; }
        vector<int> route;
        int cur = last, mask = FULL;
        while (cur != -1) {
            route.push_back(cur);
            int prev = par[mask][cur];
            mask ^= (1 << cur);
            cur = prev;
        }
        reverse(route.begin(), route.end());
        route.push_back(start);
        res.path = route; res.totalCost = best;
        cout << "  Start         : " << g.nodes[start].name << "\n";
        cout << "  Optimal Cost  : " << BOLD << best << " km\n" << RESET;
        cout << "  Optimal Route : "; printRoute(route); cout << "\n";
        cout << YELLOW << "  Time: O(2^n*n^2)  Ran: " << fixed << setprecision(4)
             << res.timeTaken << "ms\n" << RESET;
        return res;
    }

    RouteResult nearestNeighbourTSP(int start = 0) {
        RouteResult res;
        res.algorithmUsed = "Nearest Neighbour";
        int n = g.V;
        auto t1 = chrono::high_resolution_clock::now();
        cout << BOLD << GREEN;
        cout << "\n+==========================================+\n";
        cout << "|  TSP - NEAREST NEIGHBOUR (Greedy Approx) |\n";
        cout << "+==========================================+\n" << RESET;
        vector<bool> vis(n, false);
        vector<int> route;
        int cur = start, total = 0;
        vis[cur] = true; route.push_back(cur);
        for (int step = 1; step < n; step++) {
            int near = -1, md = INF;
            for (int v = 0; v < n; v++)
                if (!vis[v] && g.adjMatrix[cur][v] < md) { md = g.adjMatrix[cur][v]; near = v; }
            if (near == -1) { cout << RED << "  Disconnected graph.\n" << RESET; return res; }
            vis[near] = true; route.push_back(near); total += md; cur = near;
        }
        if (g.adjMatrix[cur][start] == INF) { cout << RED << "  Cannot close tour.\n" << RESET; return res; }
        total += g.adjMatrix[cur][start]; route.push_back(start);
        auto t2 = chrono::high_resolution_clock::now();
        res.timeTaken = chrono::duration<double, milli>(t2 - t1).count();
        res.path = route; res.totalCost = total;
        cout << "  Start        : " << g.nodes[start].name << "\n";
        cout << "  Approx Cost  : " << BOLD << total << " km\n" << RESET;
        cout << "  Route        : "; printRoute(route); cout << "\n";
        cout << YELLOW << "  Time: O(n^2)  Ran: " << fixed << setprecision(4)
             << res.timeTaken << "ms\n" << RESET;
        return res;
    }

    RouteResult backtrackingTSP(int start = 0) {
        RouteResult res;
        res.algorithmUsed = "Backtracking";
        int n = g.V;
        auto t1 = chrono::high_resolution_clock::now();
        cout << BOLD << RED;
        cout << "\n+==========================================+\n";
        cout << "|  TSP - BACKTRACKING (Brute Force+Prune)  |\n";
        cout << "+==========================================+\n" << RESET;
        if (n > 12) { cout << RED << "  n>12 is unsafe for backtracking.\n" << RESET; return res; }
        btBest = INF; btPath.clear();
        vector<bool> vis(n, false);
        vector<int> path;
        vis[start] = true; path.push_back(start);
        btSolve(start, start, 0, vis, path);
        auto t2 = chrono::high_resolution_clock::now();
        res.timeTaken = chrono::duration<double, milli>(t2 - t1).count();
        if (btBest == INF) { cout << RED << "  No Hamiltonian circuit.\n" << RESET; return res; }
        res.path = btPath; res.totalCost = btBest;
        cout << "  Start         : " << g.nodes[start].name << "\n";
        cout << "  Optimal Cost  : " << BOLD << btBest << " km\n" << RESET;
        cout << "  Route         : "; printRoute(btPath); cout << "\n";
        cout << YELLOW << "  Time: O(n!)  Ran: " << fixed << setprecision(4)
             << res.timeTaken << "ms\n" << RESET;
        return res;
    }

    void compareTSP(int start = 0) {
        RouteResult r1 = heldKarpTSP(start);
        RouteResult r2 = nearestNeighbourTSP(start);
        RouteResult r3 = backtrackingTSP(start);
        cout << BOLD;
        cout << "\n  +==============================================+\n";
        cout << "  |           TSP COMPARISON SUMMARY            |\n";
        cout << "  +======================+=========+============+\n";
        cout << "  | Algorithm            | Cost(km)| Time(ms)   |\n";
        cout << "  +======================+=========+============+\n" << RESET;
        cout << "  | Held-Karp DP         |" << setw(9) << r1.totalCost
             << "|" << setw(12) << fixed << setprecision(4) << r1.timeTaken << "|\n";
        cout << "  | Nearest Neighbour    |" << setw(9) << r2.totalCost
             << "|" << setw(12) << r2.timeTaken << "|\n";
        cout << "  | Backtracking         |" << setw(9) << r3.totalCost
             << "|" << setw(12) << r3.timeTaken << "|\n";
        cout << "  +======================+=========+============+\n";
        if (r1.totalCost > 0 && r2.totalCost > 0) {
            double ratio = (double)r2.totalCost / r1.totalCost;
            cout << "\n  Greedy Approx Ratio: " << fixed << setprecision(4) << ratio << "\n";
        }
    }
};

class DeliveryManager {
private:
    Graph& g;
    RouteOptimizer& router;
    vector<DeliveryOrder> orders;
    int nextOrderId;
public:
    DeliveryManager(Graph& graph, RouteOptimizer& r)
        : g(graph), router(r), nextOrderId(1000) {}

    void addOrder(string customer, int src, int dest, int weight, int urgency) {
        orders.push_back(DeliveryOrder(nextOrderId++, customer, src, dest, weight, urgency));
        cout << GREEN << "  Order #" << nextOrderId - 1 << " added for " << customer << "\n" << RESET;
    }

    void displayOrders() {
        cout << BOLD << CYAN << "\n  Active Delivery Orders:\n" << RESET;
        cout << "  " << setw(8)  << "ID"
                     << setw(16) << "Customer"
                     << setw(13) << "From"
                     << setw(13) << "To"
                     << setw(8)  << "Wt(kg)"
                     << setw(9)  << "Urgency"
                     << setw(12) << "Status\n";
        cout << "  " << string(79, '-') << "\n";
        for (int i = 0; i < (int)orders.size(); i++) {
            DeliveryOrder& o = orders[i];
            cout << "  " << setw(8)  << o.id
                         << setw(16) << o.customerName
                         << setw(13) << g.nodes[o.sourceNode].name
                         << setw(13) << g.nodes[o.destNode].name
                         << setw(8)  << o.weight
                         << setw(9)  << o.urgency
                         << setw(12) << o.status << "\n";
        }
        cout << "\n";
    }

    void processAllOrders() {
        sort(orders.begin(), orders.end(), orderSortCmp);
        cout << BOLD << "\n  Processing orders by urgency (highest first)...\n" << RESET;
        for (int i = 0; i < (int)orders.size(); i++) {
            if (orders[i].status == "Pending") {
                cout << "\n  Order #" << orders[i].id
                     << " for " << orders[i].customerName
                     << " (urgency=" << orders[i].urgency << ")\n";
                orders[i].status = "Dispatched";
                cout << GREEN << "  Dispatched.\n" << RESET;
            }
        }
    }

    void orderStats() {
        int pending = 0, dispatched = 0;
        for (int i = 0; i < (int)orders.size(); i++) {
            if (orders[i].status == "Pending") pending++;
            else dispatched++;
        }
        cout << BOLD << "\n  Order Statistics:\n" << RESET;
        cout << "  Total Orders : " << (int)orders.size() << "\n";
        cout << "  Pending      : " << pending << "\n";
        cout << "  Dispatched   : " << dispatched << "\n";
    }
};

class NetworkHealthChecker {
private:
    Graph& g;
public:
    NetworkHealthChecker(Graph& graph) : g(graph) {}

    void checkIsolatedNodes() {
        cout << BOLD << CYAN << "\n  Isolated Node Check:\n" << RESET;
        bool found = false;
        for (int i = 0; i < g.V; i++) {
            if (g.adjList[i].empty()) {
                cout << RED << "  Isolated: " << g.nodes[i].name << "\n" << RESET;
                found = true;
            }
        }
        if (!found) cout << GREEN << "  No isolated nodes. Network is healthy.\n" << RESET;
    }

    void checkNodeConnectivity() {
        cout << BOLD << BLUE << "\n  Node Connectivity Report:\n" << RESET;
        cout << "  " << setw(16) << "Node" << setw(10) << "Degree" << "  Connected To\n";
        cout << "  " << string(50, '-') << "\n";
        for (int i = 0; i < g.V; i++) {
            cout << "  " << setw(16) << g.nodes[i].name
                         << setw(10) << (int)g.adjList[i].size() << "  ";
            for (int j = 0; j < (int)g.adjList[i].size(); j++) {
                int v = g.adjList[i][j].first;
                int w = g.adjList[i][j].second;
                cout << g.nodes[v].name << "(" << w << ") ";
            }
            cout << "\n";
        }
    }

    void findBottlenecks() {
        cout << BOLD << YELLOW << "\n  Bottleneck Analysis (degree <= 1):\n" << RESET;
        bool found = false;
        for (int i = 0; i < g.V; i++) {
            if ((int)g.adjList[i].size() <= 1) {
                cout << RED << "  Bottleneck: " << g.nodes[i].name
                     << " (degree=" << (int)g.adjList[i].size() << ")\n" << RESET;
                found = true;
            }
        }
        if (!found) cout << GREEN << "  No bottlenecks. Network is robust.\n" << RESET;
    }

    void edgeWeightAnalysis() {
        int minW = INF, maxW = 0, totalW = 0;
        int minU = 0, minV = 0, maxU = 0, maxV = 0;
        for (int i = 0; i < (int)g.edgeList.size(); i++) {
            int w = g.edgeList[i].w;
            int u = g.edgeList[i].u;
            int v = g.edgeList[i].v;
            if (w < minW) { minW = w; minU = u; minV = v; }
            if (w > maxW) { maxW = w; maxU = u; maxV = v; }
            totalW += w;
        }
        cout << BOLD << GREEN << "\n  Edge Weight Statistics:\n" << RESET;
        cout << "  Shortest Road : " << g.nodes[minU].name << " <-> "
             << g.nodes[minV].name << " = " << minW << " km\n";
        cout << "  Longest Road  : " << g.nodes[maxU].name << " <-> "
             << g.nodes[maxV].name << " = " << maxW << " km\n";
        cout << "  Total Road KM : " << totalW << " km\n";
        cout << fixed << setprecision(2);
        cout << "  Average Road  : " << (double)totalW / (int)g.edgeList.size() << " km\n";
    }

    void priorityRanking() {
        cout << BOLD << MAGENTA << "\n  Delivery Points Ranked by Priority:\n" << RESET;
        vector<pair<int,int> > ranked;
        for (int i = 0; i < g.V; i++) ranked.push_back(make_pair(g.nodes[i].priority, i));
        sort(ranked.rbegin(), ranked.rend());
        cout << "  " << setw(6) << "Rank" << setw(16) << "Location"
             << setw(12) << "Zone" << setw(10) << "Priority\n";
        cout << "  " << string(44, '-') << "\n";
        int rank = 1;
        for (int i = 0; i < (int)ranked.size(); i++) {
            int idx = ranked[i].second;
            cout << "  " << setw(6)  << rank++
                         << setw(16) << g.nodes[idx].name
                         << setw(12) << g.nodes[idx].zone
                         << setw(10) << g.nodes[idx].priority << "\n";
        }
    }

    void zoneWiseReport() {
        cout << BOLD << CYAN << "\n  Zone-Wise Node Distribution:\n" << RESET;
        map<string, vector<int> > zones;
        for (int i = 0; i < g.V; i++) zones[g.nodes[i].zone].push_back(i);
        for (map<string, vector<int> >::iterator it = zones.begin(); it != zones.end(); ++it) {
            cout << "  Zone: " << setw(12) << it->first << " | Nodes: ";
            for (int i = 0; i < (int)it->second.size(); i++)
                cout << g.nodes[it->second[i]].name << " ";
            cout << "\n";
        }
    }

    void fullHealthReport() {
        cout << BOLD << CYAN;
        cout << "\n+==========================================+\n";
        cout << "|       NETWORK HEALTH FULL REPORT         |\n";
        cout << "+==========================================+\n" << RESET;
        checkIsolatedNodes();
        checkNodeConnectivity();
        findBottlenecks();
        edgeWeightAnalysis();
        priorityRanking();
        zoneWiseReport();
    }
};

class PathValidator {
private:
    Graph& g;
public:
    PathValidator(Graph& graph) : g(graph) {}

    bool isValidPath(const vector<int>& path) {
        if (path.empty()) return false;
        for (int i = 0; i + 1 < (int)path.size(); i++) {
            int u = path[i], v = path[i + 1];
            if (u < 0 || u >= g.V || v < 0 || v >= g.V) return false;
            if (g.adjMatrix[u][v] == INF) return false;
        }
        return true;
    }

    int computePathCost(const vector<int>& path) {
        int total = 0;
        for (int i = 0; i + 1 < (int)path.size(); i++)
            total += g.adjMatrix[path[i]][path[i + 1]];
        return total;
    }

    void printPathDetails(const vector<int>& path) {
        cout << BOLD << "\n  Path Validation Report:\n" << RESET;
        if (path.empty()) { cout << RED << "  Empty path.\n" << RESET; return; }
        cout << "  Route  : ";
        for (int i = 0; i < (int)path.size(); i++) {
            if (path[i] < 0 || path[i] >= g.V) { cout << "INVALID "; continue; }
            cout << g.nodes[path[i]].name;
            if (i + 1 < (int)path.size()) cout << " -> ";
        }
        cout << "\n";
        bool valid = isValidPath(path);
        cout << "  Valid  : " << (valid ? "\033[32mYES\033[0m" : "\033[31mNO\033[0m") << "\n";
        if (valid) {
            cout << "  Cost   : " << computePathCost(path) << " km\n";
            cout << "  Nodes  : " << (int)path.size() << "\n";
            cout << "  Edges  : " << (int)path.size() - 1 << "\n";
        }
    }

    void findKShortestCosts(int src, int dest, int k) {
        cout << BOLD << "\n  Top-" << k << " Shortest Costs: "
             << g.nodes[src].name << " -> " << g.nodes[dest].name << "\n" << RESET;
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        vector<int> cnt(g.V, 0);
        pq.push(make_pair(0, src));
        int found = 0;
        while (!pq.empty() && found < k) {
            pair<int,int> top = pq.top(); pq.pop();
            int d = top.first, u = top.second;
            cnt[u]++;
            if (cnt[u] > k) continue;
            if (u == dest) {
                found++;
                cout << "  Option " << found << ": " << d << " km\n";
            }
            for (int i = 0; i < (int)g.adjList[u].size(); i++) {
                int v = g.adjList[u][i].first;
                int w = g.adjList[u][i].second;
                if (cnt[v] < k) pq.push(make_pair(d + w, v));
            }
        }
        if (found == 0) cout << RED << "  No path found.\n" << RESET;
    }
};

class Analyzer {
private:
    Graph& g;
    vector<pair<string, double> > benchResults;
public:
    Analyzer(Graph& graph) : g(graph) {}

    void recordBench(const string& label, double ms) {
        benchResults.push_back(make_pair(label, ms));
        cout << MAGENTA << "  [BENCH] " << setw(24) << left << label
             << " --> " << fixed << setprecision(4) << ms << " ms\n" << RESET;
    }

    void displayComplexityTable() {
        cout << BOLD << CYAN;
        cout << "\n+================================================================+\n";
        cout << "|            ALGORITHM COMPLEXITY COMPARISON TABLE              |\n";
        cout << "+======================+================+==========+============+\n";
        cout << "| Algorithm            | Time           | Space    | Category   |\n";
        cout << "+======================+================+==========+============+\n" << RESET;
        cout << "| BFS                  | O(V+E)         | O(V)     | Traversal  |\n";
        cout << "| DFS                  | O(V+E)         | O(V)     | Traversal  |\n";
        cout << "| DFS Iterative        | O(V+E)         | O(V)     | Traversal  |\n";
        cout << "| Dijkstra             | O((V+E)logV)   | O(V)     | Greedy     |\n";
        cout << "| Bellman-Ford         | O(V*E)         | O(V)     | DP         |\n";
        cout << "| Floyd-Warshall       | O(V^3)         | O(V^2)   | DP         |\n";
        cout << "| Prim's MST           | O((V+E)logV)   | O(V)     | Greedy     |\n";
        cout << "| Kruskal's MST        | O(E logE)      | O(V)     | Greedy+DSU |\n";
        cout << "| TSP Held-Karp DP     | O(2^n * n^2)   | O(2^n*n) | DP Exact   |\n";
        cout << "| TSP Nearest Nbr      | O(n^2)         | O(n)     | Greedy Apx |\n";
        cout << "| TSP Backtracking     | O(n!)          | O(n)     | Brute Force|\n";
        cout << BOLD << CYAN;
        cout << "+======================+================+==========+============+\n" << RESET;
    }

    void displayBenchSummary() {
        if (benchResults.empty()) { cout << RED << "  No benchmarks recorded yet.\n" << RESET; return; }
        cout << BOLD << "\n  Benchmark Summary:\n" << RESET;
        cout << "  " << setw(26) << "Algorithm" << setw(14) << "Time(ms)\n";
        cout << "  " << string(40, '-') << "\n";
        double best = 1e18;
        int bestIdx = 0;
        for (int i = 0; i < (int)benchResults.size(); i++)
            if (benchResults[i].second < best) { best = benchResults[i].second; bestIdx = i; }
        for (int i = 0; i < (int)benchResults.size(); i++) {
            cout << "  " << setw(26) << benchResults[i].first
                         << setw(14) << fixed << setprecision(4) << benchResults[i].second;
            if (i == bestIdx) cout << GREEN << "  << fastest" << RESET;
            cout << "\n";
        }
    }

    void printObservations() {
        cout << BOLD << "\n  Key Observations:\n" << RESET;
        cout << "  1.  Dijkstra is fastest for single-source non-negative graphs.\n";
        cout << "  2.  Bellman-Ford handles negative weights but is slower O(V*E).\n";
        cout << "  3.  Floyd-Warshall computes ALL pairs in O(V^3); good for dense graphs.\n";
        cout << "  4.  Prim's and Kruskal's always yield the same MST total cost.\n";
        cout << "  5.  Kruskal's is better for sparse graphs; Prim's for dense graphs.\n";
        cout << "  6.  Held-Karp gives exact optimal TSP but is exponential in nodes.\n";
        cout << "  7.  Nearest Neighbour TSP is O(n^2) but may miss the true optimum.\n";
        cout << "  8.  Backtracking TSP is exact but only feasible for n <= 12.\n";
        cout << "  9.  Greedy algorithms sacrifice optimality for polynomial speed.\n";
        cout << " 10.  DP algorithms use extra space to guarantee optimal substructure.\n";
        cout << " 11.  TSP is NP-Complete; no known polynomial-time exact algorithm.\n";
        cout << " 12.  BFS gives shortest path (unweighted); Dijkstra for weighted.\n";
        cout << " 13.  DSU with path compression achieves near O(1) per union/find.\n";
        cout << " 14.  Graph density affects which MST algorithm is more efficient.\n";
        cout << " 15.  Approximation ratio of Nearest Neighbour is at most O(log n).\n";
    }
};

Graph* buildSampleGraph() {
    Graph* g = new Graph(8);
    g->setNode(0, "Warehouse",    "Central", 10, true);
    g->setNode(1, "Zone-Alpha",   "North",    7, false);
    g->setNode(2, "Zone-Beta",    "North",    6, false);
    g->setNode(3, "Zone-Gamma",   "East",     8, false);
    g->setNode(4, "Zone-Delta",   "East",     5, false);
    g->setNode(5, "Zone-Epsilon", "South",    9, false);
    g->setNode(6, "Zone-Zeta",    "West",     4, false);
    g->setNode(7, "Zone-Eta",     "West",     3, false);
    g->addEdge(0, 1, 10); g->addEdge(0, 2, 15); g->addEdge(0, 3, 20);
    g->addEdge(1, 2,  8); g->addEdge(1, 4, 12); g->addEdge(1, 5, 18);
    g->addEdge(2, 3,  6); g->addEdge(2, 5, 14); g->addEdge(2, 6, 13);
    g->addEdge(3, 4,  7); g->addEdge(3, 6, 11); g->addEdge(3, 7, 16);
    g->addEdge(4, 5, 11); g->addEdge(4, 7, 19); g->addEdge(5, 6,  9);
    g->addEdge(5, 7, 17); g->addEdge(6, 7, 10); g->addEdge(0, 4, 25);
    g->addEdge(0, 6, 30); g->addEdge(1, 7, 22); g->addEdge(0, 5, 28);
    g->addEdge(2, 7, 21); g->addEdge(0, 7, 35); g->addEdge(1, 6, 20);
    return g;
}

class MainController {
private:
    Graph*                graph;
    RouteOptimizer*       router;
    TSPOptimizer*         tspOpt;
    MSTBuilder*           mstBuild;
    GraphTraversal*       traverser;
    DeliveryManager*      dlvMgr;
    NetworkHealthChecker* healthChk;
    PathValidator*        pathVal;
    Analyzer*             analyzer;

    void cleanup() {
        delete graph;     graph     = NULL;
        delete router;    router    = NULL;
        delete tspOpt;    tspOpt    = NULL;
        delete mstBuild;  mstBuild  = NULL;
        delete traverser; traverser = NULL;
        delete dlvMgr;    dlvMgr    = NULL;
        delete healthChk; healthChk = NULL;
        delete pathVal;   pathVal   = NULL;
        delete analyzer;  analyzer  = NULL;
    }

    void loadGraph() {
        cleanup();
        graph     = buildSampleGraph();
        router    = new RouteOptimizer(*graph);
        tspOpt    = new TSPOptimizer(*graph);
        mstBuild  = new MSTBuilder(*graph);
        traverser = new GraphTraversal(*graph);
        dlvMgr    = new DeliveryManager(*graph, *router);
        healthChk = new NetworkHealthChecker(*graph);
        pathVal   = new PathValidator(*graph);
        analyzer  = new Analyzer(*graph);
        dlvMgr->addOrder("Ramesh Kumar",  0, 5, 10, 9);
        dlvMgr->addOrder("Priya Sharma",  0, 3,  5, 7);
        dlvMgr->addOrder("Amit Verma",    1, 7, 20, 5);
        dlvMgr->addOrder("Sunita Gupta",  2, 6,  8, 8);
        dlvMgr->addOrder("Ravi Tiwari",   0, 4, 15, 6);
        cout << GREEN << "\n  8-node network loaded with 5 sample orders.\n" << RESET;
        graph->displayNetwork();
    }

    bool check() {
        if (!graph) { cout << RED << "  Load network first (option 1).\n" << RESET; return false; }
        return true;
    }

    int getSrc() {
        cout << "  Source node (0-" << graph->V - 1 << "): ";
        int s; cin >> s;
        if (s < 0 || s >= graph->V) { cout << YELLOW << "  Invalid. Using 0.\n" << RESET; return 0; }
        return s;
    }

    void printBanner() {
        cout << BOLD << CYAN;
        cout << "\n+==============================================================+\n";
        cout << "|    INTELLIGENT ROUTE & DELIVERY OPTIMIZATION SYSTEM         |\n";
        cout << "|          Design and Analysis of Algorithms - DAA            |\n";
        cout << "+==============================================================+\n";
        cout << "|  Prisha Singh (005)  | Latika Singh (012) | Pawani (015)    |\n";
        cout << "|  Submitted To: Dr. Krishna Asawa  | IT Branch  | 2025-26   |\n";
        cout << "+==============================================================+\n" << RESET;
    }

    void printMenu() {
        cout << BOLD << YELLOW;
        cout << "\n  +---------------------- MAIN MENU ----------------------+\n" << RESET;
        cout << "  |  1.  Load Delivery Network (8 nodes)                  |\n";
        cout << "  |  2.  Display Network Map + Matrix + Stats             |\n";
        cout << "  |  ---------------- Graph Traversal ------------------  |\n";
        cout << "  |  3.  BFS   |  4. DFS Recursive   |  5. DFS Iterative  |\n";
        cout << "  |  6.  Topological Sort                                 |\n";
        cout << "  |  ---------------- Shortest Path ---------------------  |\n";
        cout << "  |  7.  Dijkstra's Algorithm                             |\n";
        cout << "  |  8.  Bellman-Ford Algorithm                           |\n";
        cout << "  |  9.  Floyd-Warshall (All-Pairs DP)                    |\n";
        cout << "  |  10. Graph Center & Eccentricity                      |\n";
        cout << "  |  ---------------- MST Algorithms --------------------  |\n";
        cout << "  |  11. Prim's MST   |  12. Kruskal's MST                |\n";
        cout << "  |  13. Compare Both MST Algorithms                      |\n";
        cout << "  |  ------------------- TSP ----------------------------  |\n";
        cout << "  |  14. TSP Held-Karp DP (Exact)                         |\n";
        cout << "  |  15. TSP Nearest Neighbour (Greedy)                   |\n";
        cout << "  |  16. TSP Backtracking (Brute Force)                   |\n";
        cout << "  |  17. Compare All TSP Algorithms                       |\n";
        cout << "  |  ---------------- Delivery Manager ------------------  |\n";
        cout << "  |  18. View Orders  |  19. Process All Orders           |\n";
        cout << "  |  20. Order Statistics                                  |\n";
        cout << "  |  ---------------- Network Health --------------------  |\n";
        cout << "  |  21. Full Network Health Report                        |\n";
        cout << "  |  22. Path Validation & K-Shortest Costs                |\n";
        cout << "  |  -------------------- Analysis ----------------------  |\n";
        cout << "  |  23. Run ALL Algorithms + Full Benchmark               |\n";
        cout << "  |  24. Complexity Comparison Table                       |\n";
        cout << "  |  25. Benchmark Summary + Key Observations              |\n";
        cout << "  |  0.  Exit                                              |\n";
        cout << "  +--------------------------------------------------------+\n";
        cout << "  Choice: ";
    }

public:
    MainController() {
        graph     = NULL;
        router    = NULL;
        tspOpt    = NULL;
        mstBuild  = NULL;
        traverser = NULL;
        dlvMgr    = NULL;
        healthChk = NULL;
        pathVal   = NULL;
        analyzer  = NULL;
    }

    ~MainController() { cleanup(); }

    void run() {
        printBanner();
        int ch;
        do {
            printMenu();
            cin >> ch;
            cout << "\n";
            switch (ch) {
            case 1:  loadGraph(); break;
            case 2:
                if (check()) {
                    graph->displayAdjList();
                    graph->displayMatrix();
                    graph->displayEdgeList();
                    graph->displayGraphStats();
                }
                break;
            case 3:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    traverser->bfs(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("BFS", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 4:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    traverser->dfs(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("DFS", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 5:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    traverser->dfsIterative(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("DFS-Iter", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 6:  if (check()) { traverser->topologicalSort(); } break;
            case 7:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    router->dijkstra(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("Dijkstra", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 8:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    router->bellmanFord(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("Bellman-Ford", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 9:
                if (check()) {
                    auto t1 = chrono::high_resolution_clock::now();
                    router->floydWarshall();
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("Floyd-W", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 10: if (check()) { router->analyzeGraphCenter(); } break;
            case 11:
                if (check()) {
                    auto t1 = chrono::high_resolution_clock::now();
                    mstBuild->primMST();
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("Prim MST", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 12:
                if (check()) {
                    auto t1 = chrono::high_resolution_clock::now();
                    mstBuild->kruskalMST();
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("Kruskal MST", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 13: if (check()) { mstBuild->compareMST(); } break;
            case 14:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    tspOpt->heldKarpTSP(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("TSP HK-DP", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 15:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    tspOpt->nearestNeighbourTSP(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("TSP Greedy", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 16:
                if (check()) {
                    int s = getSrc();
                    auto t1 = chrono::high_resolution_clock::now();
                    tspOpt->backtrackingTSP(s);
                    auto t2 = chrono::high_resolution_clock::now();
                    analyzer->recordBench("TSP BT", chrono::duration<double,milli>(t2-t1).count());
                }
                break;
            case 17: if (check()) { int s = getSrc(); tspOpt->compareTSP(s); } break;
            case 18: if (check()) { dlvMgr->displayOrders(); } break;
            case 19: if (check()) { dlvMgr->processAllOrders(); } break;
            case 20: if (check()) { dlvMgr->orderStats(); } break;
            case 21: if (check()) { healthChk->fullHealthReport(); } break;
            case 22:
                if (check()) {
                    vector<int> samplePath;
                    samplePath.push_back(0);
                    samplePath.push_back(1);
                    samplePath.push_back(2);
                    samplePath.push_back(5);
                    pathVal->printPathDetails(samplePath);
                    pathVal->findKShortestCosts(0, 7, 3);
                }
                break;
            case 23:
                if (check()) {
                    cout << BOLD << "\n  Running ALL algorithms from node 0...\n" << RESET;
                    { auto t1=chrono::high_resolution_clock::now(); traverser->bfs(0);             auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("BFS",          chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); traverser->dfs(0);             auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("DFS",          chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); traverser->dfsIterative(0);    auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("DFS-Iter",     chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); router->dijkstra(0);           auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("Dijkstra",     chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); router->bellmanFord(0);        auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("Bellman-Ford", chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); router->floydWarshall();       auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("Floyd-W",      chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); mstBuild->primMST();           auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("Prim MST",     chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); mstBuild->kruskalMST();        auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("Kruskal MST",  chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); tspOpt->heldKarpTSP(0);        auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("TSP HK-DP",    chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); tspOpt->nearestNeighbourTSP(0);auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("TSP Greedy",   chrono::duration<double,milli>(t2-t1).count()); }
                    { auto t1=chrono::high_resolution_clock::now(); tspOpt->backtrackingTSP(0);    auto t2=chrono::high_resolution_clock::now(); analyzer->recordBench("TSP BT",       chrono::duration<double,milli>(t2-t1).count()); }
                    healthChk->fullHealthReport();
                    analyzer->displayComplexityTable();
                    analyzer->displayBenchSummary();
                }
                break;
            case 24: analyzer->displayComplexityTable(); break;
            case 25:
                if (check()) {
                    analyzer->displayBenchSummary();
                    analyzer->printObservations();
                }
                break;
            case 0:  cout << GREEN << "  Exiting. Thank you!\n" << RESET; break;
            default: cout << RED << "  Invalid choice.\n" << RESET;
            }
        } while (ch != 0);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    MainController ctrl;
    ctrl.run();
    return 0;
}