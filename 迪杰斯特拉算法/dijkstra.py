"""迪杰斯特拉算法 (Dijkstra's Algorithm) 实现
支持有向图和无向图，使用优先队列优化
"""

import heapq


def dijkstra(graph, start):
    """
    迪杰斯特拉算法求单源最短路径

    参数:
        graph: 邻接表表示的图，格式 {顶点: [(邻居, 权重), ...]}
        start: 起始顶点

    返回:
        dist: 字典，{顶点: 最短距离}
        prev: 字典，{顶点: 前驱顶点}，用于重构路径
    """
    # 初始化
    dist = {node: float('inf') for node in graph}
    prev = {node: None for node in graph}
    dist[start] = 0

    # 优先队列：(当前距离, 顶点)
    pq = [(0, start)]
    visited = set()

    while pq:
        current_dist, u = heapq.heappop(pq)

        # 跳过已处理的顶点
        if u in visited:
            continue
        visited.add(u)

        # 遍历邻居
        for v, weight in graph[u]:
            if v in visited:
                continue
            new_dist = current_dist + weight
            if new_dist < dist[v]:
                dist[v] = new_dist
                prev[v] = u
                heapq.heappush(pq, (new_dist, v))

    return dist, prev


def reconstruct_path(prev, start, end):
    """根据前驱表重构最短路径"""
    path = []
    current = end
    while current is not None:
        path.append(current)
        current = prev.get(current)
    path.reverse()
    return path if path[0] == start else []


if __name__ == "__main__":
    # ========== 示例 1：无向图 ==========
    print("=" * 50)
    print("示例 1：无向图")
    print("=" * 50)

    graph_undirected = {
        'A': [('B', 4), ('C', 2)],
        'B': [('A', 4), ('C', 1), ('D', 3)],
        'C': [('A', 2), ('B', 1), ('D', 1)],
        'D': [('B', 3), ('C', 1)],
    }

    dist, prev = dijkstra(graph_undirected, 'A')

    print("从 A 出发到各顶点的最短距离：")
    for node in sorted(dist):
        path = reconstruct_path(prev, 'A', node)
        print(f"  A → {node} : 距离 = {dist[node]}, 路径 = {' → '.join(path)}")

    # ========== 示例 2：有向图 ==========
    print("\n" + "=" * 50)
    print("示例 2：有向图")
    print("=" * 50)

    graph_directed = {
        'S': [('A', 10), ('C', 3)],
        'A': [('B', 2), ('C', 1)],
        'B': [('D', 4)],
        'C': [('A', 4), ('B', 8), ('D', 2)],
        'D': [('B', 5)],
    }

    dist2, prev2 = dijkstra(graph_directed, 'S')

    print("从 S 出发到各顶点的最短距离：")
    for node in sorted(dist2):
        path = reconstruct_path(prev2, 'S', node)
        print(f"  S → {node} : 距离 = {dist2[node]}, 路径 = {' → '.join(path)}")
