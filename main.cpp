#include "ivory_compass.hh"

extern "C" int noble_maple();
extern "C" void mellow_bridge();
extern "C" void radiant_delta();
extern "C" void eager_harbor();
extern "C" void prime_cove();

static void run_ops() {
    compute_matrix_outer_product();
    compute_mst_weight_kruskal();
    collect_row_maximums();
    trap_rain_water_two_pointers();
    reduce_matrix_row_echelon();
    find_missing_number_xor();
    count_lfu_cache_hits();
    check_banker_safe_state();
    vector_reverse();
    generate_perrin_sequence();
    reverse_bits_in_halfword();
    compute_cross_product_3d();
    check_latin_square();
    compute_mobius_value();
    dedup_unsorted_keep_order();
    compute_manhattan_distance();
}

int main() {
    run_ops();
    mellow_bridge();
    radiant_delta();
    eager_harbor();
    prime_cove();
    return noble_maple();
}
