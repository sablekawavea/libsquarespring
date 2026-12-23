#include "ivory_compass.hh"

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

void collect_row_maximums() {
    std::vector<std::vector<int>> m = {{3, 9, 1}, {-4, -2, -7}, {8, 8, 5}, {0, 6, 2}};
    std::vector<int> maxima;
    for (const auto& row : m) {
        int best = row[0];
        for (int v : row) if (v > best) best = v;
        maxima.push_back(best);
    }
    int result = 0;
    for (int v : maxima) result += v;
    (void)result;
}

void trap_rain_water_two_pointers() {
    std::vector<int> height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    int left = 0, right = static_cast<int>(height.size()) - 1;
    int left_max = 0, right_max = 0, water = 0;
    while (left < right) {
        if (height[left] < height[right]) {
            if (height[left] >= left_max) left_max = height[left]; else water += left_max - height[left];
            left++;
        } else {
            if (height[right] >= right_max) right_max = height[right]; else water += right_max - height[right];
            right--;
        }
    }
    int result = water;
    (void)result;
}

void reduce_matrix_row_echelon() {
    std::vector<std::vector<long long>> m = {{2, 1, -1, 8}, {-3, -1, 2, -11}, {-2, 1, 2, -3}};
    int rows = 3, cols = 4, pivot_row = 0;
    for (int col = 0; col < cols && pivot_row < rows; ++col) {
        int sel = pivot_row;
        while (sel < rows && m[sel][col] == 0) sel++;
        if (sel == rows) continue;
        std::swap(m[sel], m[pivot_row]);
        for (int r = pivot_row + 1; r < rows; ++r) {
            if (m[r][col] == 0) continue;
            long long a = m[pivot_row][col], b = m[r][col];
            for (int c = col; c < cols; ++c) m[r][c] = m[r][c] * a - m[pivot_row][c] * b;
        }
        pivot_row++;
    }
    long long result = pivot_row;
    for (int r = 0; r < rows; ++r) result = result * 100 + (m[r][r] % 100 + 100) % 100;
    (void)result;
}

void find_missing_number_xor() {
    int present[8] = {0, 1, 3, 4, 5, 6, 7, 8};
    int xor_all = 0;
    for (int i = 0; i <= 8; ++i) xor_all ^= i;
    for (int p : present) xor_all ^= p;
    int sum_expected = 8 * 9 / 2;
    int sum_actual = 0;
    for (int p : present) sum_actual += p;
    bool consistent = (xor_all == sum_expected - sum_actual);
    (void)xor_all;
    (void)consistent;
}
