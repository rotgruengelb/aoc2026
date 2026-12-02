#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>

using namespace std;

namespace {
    template<typename C> concept IndexComparator = std::predicate<C, std::size_t, std::size_t>;
    template<typename K> concept ValueFilter = std::predicate<K, int>;

    template<IndexComparator Compare, ValueFilter Keep>
    vector<size_t> select_indices(const vector<int> &values,
                                  size_t n,
                                  Compare cmp,
                                  Keep keep) {
        vector<size_t> indices;
        indices.reserve(values.size());
        for (size_t i = 0; i < values.size(); ++i)
            if (keep(values[i])) indices.push_back(i);

        const size_t take = min(n, indices.size());
        partial_sort(indices.begin(), indices.begin() + take, indices.end(), cmp);
        indices.resize(take);
        return indices;
    }

    vector<size_t> top_n(const vector<int> &values, size_t n) {
        return select_indices(values, n,
                              [&](size_t a, size_t b) {
                                  return values[a] != values[b] ? values[a] > values[b] : a < b;
                              },
                              [](int) { return true; });
    }

    vector<size_t> bottom_n_nonzero(const vector<int> &values, size_t n) {
        return select_indices(values, n,
                              [&](size_t a, size_t b) {
                                  return values[a] != values[b] ? values[a] < values[b] : a < b;
                              },
                              [](int v) { return v != 0; });
    }

    int product_of(const vector<size_t> &indices) {
        int product = 1;
        for (size_t i: indices) product *= i;
        return product;
    }
}

int main() {
    string str;
    vector<int> count;

    cout << "Paste input:" << endl;

    while (getline(cin, str)) {
        if (str.empty()) {
            break;
        }
        auto i = stoi(str);
        if (i >= count.size()) {
            count.resize(i + 1);
            count.insert(count.begin() + stoi(str), 1);
        } else {
            count[i]++;
        }
    }

    for (auto i: count) {
        cout << i << endl;
    }

    cout << product_of(top_n(count, 3)) << endl;
    cout << product_of(bottom_n_nonzero(count, 3)) << endl;

    return 0;
}
