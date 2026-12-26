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

void count_lfu_cache_hits() {
    const int capacity = 2;
    std::vector<int> keys, freq, age;
    int hits = 0, tick = 0;
    for (int key : {2, 2, 1, 3, 2, 3, 4, 3}) {
        tick++;
        int pos = -1;
        for (std::size_t i = 0; i < keys.size(); ++i) if (keys[i] == key) pos = static_cast<int>(i);
        if (pos >= 0) { hits++; freq[pos]++; age[pos] = tick; continue; }
        if (static_cast<int>(keys.size()) == capacity) {
            int victim = 0;
            for (std::size_t i = 1; i < keys.size(); ++i)
                if (freq[i] < freq[victim] || (freq[i] == freq[victim] && age[i] < age[victim])) victim = static_cast<int>(i);
            keys.erase(keys.begin() + victim); freq.erase(freq.begin() + victim); age.erase(age.begin() + victim);
        }
        keys.push_back(key); freq.push_back(1); age.push_back(tick);
    }
    int result = hits;
    (void)result;
}

void check_banker_safe_state() {
    std::vector<std::vector<int>> allocation = {{0, 1, 0}, {2, 0, 0}, {3, 0, 2}, {2, 1, 1}, {0, 0, 2}};
    std::vector<std::vector<int>> maximum = {{7, 5, 3}, {3, 2, 2}, {9, 0, 2}, {2, 2, 2}, {4, 3, 3}};
    std::vector<int> available = {3, 3, 2};
    std::vector<bool> finished(allocation.size(), false);
    std::vector<int> sequence;
    for (bool progress = true; progress;) {
        progress = false;
        for (std::size_t p = 0; p < allocation.size(); ++p) {
            bool fits = !finished[p];
            for (std::size_t r = 0; fits && r < available.size(); ++r) fits = maximum[p][r] - allocation[p][r] <= available[r];
            if (!fits) continue;
            for (std::size_t r = 0; r < available.size(); ++r) available[r] += allocation[p][r];
            finished[p] = true;
            sequence.push_back(static_cast<int>(p));
            progress = true;
        }
    }
    int result = sequence.size() == allocation.size() ? 1 : 0;
    for (int p : sequence) result = result * 10 + p;
    (void)result;
}

void vector_reverse() {
    std::vector<int> values;
    values.push_back(1);
    values.push_back(2);
    values.push_back(3);
    std::vector<int> rev;
    for (std::size_t i = values.size(); i > 0; --i) rev.push_back(values[i - 1]);
    (void)rev;
}

void generate_perrin_sequence() {
    long long p0 = 3, p1 = 0, p2 = 2;
    int n = 30;
    for (int i = 3; i <= n; ++i) {
        long long p3 = p0 + p1;
        p0 = p1;
        p1 = p2;
        p2 = p3;
    }
    bool divides_index_claim = (n > 1 && p2 % n == 0);
    (void)p2;
    (void)divides_index_claim;
}

void reverse_bits_in_halfword() {
    unsigned int half = 0xA53Cu;
    half = ((half & 0x5555u) << 1) | ((half >> 1) & 0x5555u);
    half = ((half & 0x3333u) << 2) | ((half >> 2) & 0x3333u);
    half = ((half & 0x0F0Fu) << 4) | ((half >> 4) & 0x0F0Fu);
    half = ((half & 0x00FFu) << 8) | ((half >> 8) & 0x00FFu);
    unsigned int result = half & 0xFFFFu;
    (void)result;
}

void compute_cross_product_3d() {
    long long a[3] = {2, 3, 4};
    long long b[3] = {5, 6, 7};
    long long cx = a[1] * b[2] - a[2] * b[1];
    long long cy = a[2] * b[0] - a[0] * b[2];
    long long cz = a[0] * b[1] - a[1] * b[0];
    long long perpendicular_check = cx * a[0] + cy * a[1] + cz * a[2];
    long long magnitude_sq = cx * cx + cy * cy + cz * cz;
    long long result = magnitude_sq + perpendicular_check;
    (void)result;
}

void check_latin_square() {
    std::vector<std::string> square = {"1234", "2341", "3412", "4123"};
    int n = static_cast<int>(square.size());
    int bad_lines = 0;
    for (int i = 0; i < n; ++i) {
        std::vector<int> row_seen(static_cast<std::size_t>(n + 1), 0), col_seen(static_cast<std::size_t>(n + 1), 0);
        for (int j = 0; j < n; ++j) { row_seen[square[i][j] - '0']++; col_seen[square[j][i] - '0']++; }
        for (int v = 1; v <= n; ++v) { if (row_seen[v] != 1) bad_lines++; if (col_seen[v] != 1) bad_lines++; }
    }
    int result = bad_lines;
    (void)result;
}

void compute_mobius_value() {
    int n = 30;
    int prime_factors = 0;
    bool squared = false;
    for (int p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;
        int e = 0;
        while (n % p == 0) { n /= p; ++e; }
        if (e > 1) squared = true;
        ++prime_factors;
    }
    if (n > 1) ++prime_factors;
    int mu = squared ? 0 : (prime_factors % 2 == 0 ? 1 : -1);
    (void)mu;
}

void dedup_unsorted_keep_order() {
    std::vector<int> raw = {7, 2, 7, 9, 2, 4, 9, 1, 4, 7};
    std::vector<int> unique;
    for (int value : raw) {
        bool seen = false;
        for (int u : unique) {
            if (u == value) { seen = true; break; }
        }
        if (!seen) unique.push_back(value);
    }
    std::string joined;
    for (int u : unique) joined += std::to_string(u) + ",";
    (void)joined;
}

void compute_manhattan_distance() {
    int ax[5] = {1, 4, -2, 7, 0};
    int ay[5] = {3, -1, 5, 2, 8};
    long long distance = 0;
    for (int i = 0; i < 5; ++i) {
        int d = ax[i] - ay[i];
        distance += d < 0 ? -d : d;
    }
    (void)distance;
}
