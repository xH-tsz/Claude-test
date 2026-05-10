/**
 * 迪杰斯特拉算法 (Dijkstra's Algorithm) 实现
 * 使用优先队列优化，支持有向图和无向图
 */
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

// 图：邻接表，每条边为 (目标顶点, 权重)
using Edge = pair<int, int>;
using Graph = vector<vector<Edge>>;

/**
 * 迪杰斯特拉算法
 * @param graph 邻接表图
 * @param start 起始顶点
 * @return dist  最短距离数组
 * @return prev  前驱顶点数组（用于重构路径）
 */
pair<vector<int>, vector<int>> dijkstra(const Graph& graph, int start) {
    int n = graph.size();
    vector<int> dist(n, INT_MAX);
    vector<int> prev(n, -1);
    dist[start] = 0;

    // 最小堆：(距离, 顶点)
    priority_queue<Edge, vector<Edge>, greater<>> pq;
    pq.push({0, start});

    vector<bool> visited(n, false);

    while (!pq.empty()) {
        auto [current_dist, u] = pq.top();
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (auto [v, weight] : graph[u]) {
            if (visited[v]) continue;
            int new_dist = current_dist + weight;
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                prev[v] = u;
                pq.push({new_dist, v});
            }
        }
    }

    return {dist, prev};
}

/**
 * 重构最短路径
 */
vector<int> reconstruct_path(const vector<int>& prev, int start, int end) {
    vector<int> path;
    for (int cur = end; cur != -1; cur = prev[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    if (path.empty() || path[0] != start) {
        return {};
    }
    return path;
}

/**
 * 打印结果
 */
void print_result(const vector<int>& dist, const vector<int>& prev,
                  int start, const vector<string>& names) {
    for (int i = 0; i < dist.size(); i++) {
        cout << "  " << names[start] << " → " << names[i]
             << " : 距离 = ";
        if (dist[i] == INT_MAX) {
            cout << "不可达";
        } else {
            cout << dist[i];
        }

        auto path = reconstruct_path(prev, start, i);
        if (!path.empty()) {
            cout << ", 路径 = ";
            for (size_t j = 0; j < path.size(); j++) {
                if (j > 0) cout << " → ";
                cout << names[path[j]];
            }
        }
        cout << endl;
    }
}

int main() {
    // ========== 示例 1：无向图 ==========
    cout << "==================================================" << endl;
    cout << "示例 1：无向图" << endl;
    cout << "==================================================" << endl;

    Graph graph1(4);
    graph1[0] = {{1, 4}, {2, 2}};           // A
    graph1[1] = {{0, 4}, {2, 1}, {3, 3}};   // B
    graph1[2] = {{0, 2}, {1, 1}, {3, 1}};   // C
    graph1[3] = {{1, 3}, {2, 1}};           // D

    auto [dist1, prev1] = dijkstra(graph1, 0);
    print_result(dist1, prev1, 0, {"A", "B", "C", "D"});

    // ========== 示例 2：有向图 ==========
    cout << "\n==================================================" << endl;
    cout << "示例 2：有向图" << endl;
    cout << "==================================================" << endl;

    Graph graph2(5);
    graph2[0] = {{1, 10}, {2, 3}};          // S
    graph2[1] = {{2, 1}, {3, 2}};           // A
    graph2[2] = {{1, 4}, {3, 8}, {4, 2}};   // C
    graph2[3] = {{4, 4}};                    // B
    graph2[4] = {{3, 5}};                    // D

    auto [dist2, prev2] = dijkstra(graph2, 0);
    print_result(dist2, prev2, 0, {"S", "A", "C", "B", "D"});

    return 0;
}
