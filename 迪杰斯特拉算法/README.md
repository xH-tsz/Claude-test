# 迪杰斯特拉算法 (Dijkstra's Algorithm)

## 概述

**迪杰斯特拉算法** 是由荷兰计算机科学家 **Edsger W. Dijkstra** 于 1956 年提出的一种经典图论算法。它用于解决 **带权有向图/无向图中单源最短路径问题**，即从一个起点出发，找到到达其他所有顶点的最短路径。

> **核心思想**：贪心策略 — 每次从未访问的顶点中选择距离起点最近的顶点，然后更新其邻居的距离。

---

## 适用条件

| 条件 | 说明 |
|------|------|
| ✅ 图中所有边的权值必须 **非负** | 不能有负权边（否则用 Bellman-Ford） |
| ✅ 有向图或无向图均可 | 无向边视为两条方向相反的有向边 |
| ✅ 单源最短路径 | 一个起点到所有其他点的最短路径 |

---

## 算法步骤

### 通俗理解

1. 起点到自身的距离为 `0`，到其他所有点的距离初始化为 `∞`
2. 每次从 **未确定最短路径** 的点中，选当前距离最小的点
3. 用这个点去更新它的邻居的距离（如果走这条路更近就更新）
4. 重复步骤 2-3，直到所有点的最短路径都被确定

### 伪代码

```
function Dijkstra(graph, start):
    dist = [∞, ∞, ..., 0, ..., ∞]    // 起点距离为 0
    visited = [false, false, ...]

    for i = 0 to n-1:
        u = 未访问顶点中 dist 最小的顶点
        visited[u] = true

        for v in graph[u] 的邻居:
            if !visited[v] and dist[u] + weight(u,v) < dist[v]:
                dist[v] = dist[u] + weight(u,v)

    return dist
```

---

## 图解示例

以下图为例，计算从顶点 **A** 到其他所有顶点的最短路径：

```
       4
  A ------- B
  |        /|\
2 |     /   |  3
  |  /     |
  C ------- D
       1
```

### 手动模拟

| 步骤 | 当前顶点 | dist A | dist B | dist C | dist D | 说明 |
|------|----------|--------|--------|--------|--------|------|
| 0 | - | 0 | ∞ | ∞ | ∞ | 初始化 |
| 1 | **A** | 0 | 4 | 2 | ∞ | 从 A 更新 B、C |
| 2 | **C** | 0 | 3 | 2 | 3 | 从 C 更新 B、D |
| 3 | **B** | 0 | 3 | 2 | 3 | 从 B 更新（无更优） |
| 4 | **D** | 0 | 3 | 2 | 3 | 全部确定 |

**最终结果：**
- A → A: 0
- A → B: 3（A → C → B）
- A → C: 2（A → C）
- A → D: 3（A → C → D）

---

## 代码实现

### Python 实现

```python
import heapq


def dijkstra(graph, start):
    """
    graph: 邻接表，{顶点: [(邻居, 权重), ...]}
    start: 起始顶点
    返回: {顶点: 最短距离}
    """
    # 初始化距离表
    dist = {node: float('inf') for node in graph}
    dist[start] = 0

    # 优先队列：(距离, 顶点)
    pq = [(0, start)]
    visited = set()

    while pq:
        current_dist, u = heapq.heappop(pq)

        if u in visited:
            continue
        visited.add(u)

        for v, weight in graph[u]:
            if v in visited:
                continue
            new_dist = current_dist + weight
            if new_dist < dist[v]:
                dist[v] = new_dist
                heapq.heappush(pq, (new_dist, v))

    return dist


if __name__ == "__main__":
    # 构建图（无向图）
    graph = {
        'A': [('B', 4), ('C', 2)],
        'B': [('A', 4), ('C', 1), ('D', 3)],
        'C': [('A', 2), ('B', 1), ('D', 1)],
        'D': [('B', 3), ('C', 1)],
    }

    result = dijkstra(graph, 'A')
    print("从 A 出发到各顶点的最短距离：")
    for node, distance in sorted(result.items()):
        print(f"  A → {node} : {distance}")
```

### C++ 实现

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

// 定义图：邻接表，每个元素为 (邻居, 权重)
using Graph = vector<vector<pair<int, int>>>;

vector<int> dijkstra(const Graph& graph, int start) {
    int n = graph.size();
    vector<int> dist(n, INT_MAX);
    dist[start] = 0;

    // 优先队列：(距离, 顶点)，最小堆
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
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
                pq.push({new_dist, v});
            }
        }
    }

    return dist;
}

int main() {
    // 构建图（无向图，顶点数 = 4）
    Graph graph(4);
    graph[0] = {{1, 4}, {2, 2}};           // A
    graph[1] = {{0, 4}, {2, 1}, {3, 3}};   // B
    graph[2] = {{0, 2}, {1, 1}, {3, 1}};   // C
    graph[3] = {{1, 3}, {2, 1}};           // D

    vector<int> dist = dijkstra(graph, 0);

    cout << "从 A 出发到各顶点的最短距离：" << endl;
    for (int i = 0; i < dist.size(); i++) {
        cout << "  A → " << char('A' + i) << " : " << dist[i] << endl;
    }

    return 0;
}
```

---

## 时间复杂度分析

| 实现方式 | 时间复杂度 | 说明 |
|----------|-----------|------|
| **普通数组实现** | O(V²) | 适用于稠密图 |
| **二叉堆 + 邻接表** | O((V+E) log V) ≈ O(E log V) | 适用于稀疏图，最常用 |
| **斐波那契堆** | O(E + V log V) | 理论最优，实现复杂 |

> 其中 V = 顶点数，E = 边数

---

## 常见变种

| 变种 | 说明 |
|------|------|
| **双向 Dijkstra** | 从起点和终点同时搜索，相遇即停止，适合大规模图 |
| **A\* 算法** | 引入启发式函数加速搜索，常用于地图导航 |
| **堆优化 Dijkstra** | 使用优先队列代替线性查找，是工程中最常用的版本 |

---

## 总结

- ✅ **适用场景**：非负权图、单源最短路径
- ❌ **不适用场景**：含负权边的图（此时请用 Bellman-Ford 或 SPFA）
- 💡 **工程建议**：优先使用 **堆优化版本**（Python `heapq` / C++ `priority_queue`）

> Dijkstra 算法简洁优雅，是每个程序员必须掌握的基础算法之一。它不仅是最短路径问题的基石，也是训练 **贪心思想** 和 **图论思维** 的优秀范例。
