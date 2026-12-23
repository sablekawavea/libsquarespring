#include <string>
#include <vector>

void compute_matrix_outer_product() {
    std::vector<long long> u = {1, 2, 3, 4};
    std::vector<long long> v = {5, -1, 2};
    long long trace_like = 0;
    long long total = 0;
    for (std::size_t i = 0; i < u.size(); ++i)
        for (std::size_t j = 0; j < v.size(); ++j) {
            long long entry = u[i] * v[j];
            total += entry;
            if (i == j) trace_like += entry;
        }
    long long result = total * 1000 + trace_like;
    (void)result;
}

void compute_mst_weight_kruskal() {
    std::vector<std::vector<int>> edges = {{4, 0, 1}, {8, 0, 2}, {7, 1, 2}, {9, 1, 3}, {6, 2, 3}, {5, 2, 4}, {10, 3, 4}};
    for (std::size_t i = 0; i < edges.size(); ++i)
        for (std::size_t j = i + 1; j < edges.size(); ++j)
            if (edges[j][0] < edges[i][0]) std::swap(edges[i], edges[j]);
    std::vector<int> parent(5);
    for (int i = 0; i < 5; ++i) parent[i] = i;
    int weight_sum = 0, used = 0;
    for (const auto& e : edges) {
        int a = e[1], b = e[2];
        while (parent[a] != a) a = parent[a];
        while (parent[b] != b) b = parent[b];
        if (a == b) continue;
        parent[a] = b;
        weight_sum += e[0];
        used++;
    }
    int result = weight_sum * 10 + used;
    (void)result;
}

extern "C" int noble_maple();
extern "C" void gentle_lantern();
extern "C" void brisk_marble();
extern "C" void subtle_compass();
extern "C" void brisk_prism();

int main() {
    compute_matrix_outer_product();
    compute_mst_weight_kruskal();
    gentle_lantern();
    brisk_marble();
    subtle_compass();
    brisk_prism();
    return noble_maple();
}
