
#include <cassert>
// #include <cstddef>
// #include <cstdint>
#include <sys/types.h>
#include <tuple>
#include <vector>
// #include <iostream>

using idx = u_int32_t;
using val = u_int32_t;
// we only need small tables in our case (so gain little storage), with not so big values (unless graphs with > 10⁹ nodes)

template <typename T> void display_vector(std::vector<T> vec);

struct interval {  // just a clean tuple
    idx lower;
    idx upper;
};


// NOTE : reconsidering the structure with tables, and beginning to fill from the end ... (padding with 0s in O(1))
// (check this claim; for the moment, merging takes O(n) time)

// note : swap can be very fast, we store int, and are only interested in the min ... just modify the index !
// also, think about storing a large table (size n) and making pointers in function of the value, with the heap being just a sorted list (retain intervals ...)

// another possibility : if going throug ancesters (with >>) is fast (1-indexed), decr can be log(log(n)) with dicho
// suggestion for going down ? seems difficult

/*

    The purpose is to maintain sorted tables of little values that can be updated only with incr / decr

*/


class miniheap {
    // new idea : store a fixed-size sorted vector, and retain intervals of indexes
    private:
        std::vector<val> values;  // maintained as a sorted vector
        std::vector<idx> index;  // the permutation of entries
        std::vector<interval*> intervals;  // the intervals of equal values

        void inline swap(idx i, idx j);  // swaps the indexes, inlined for perfs

    public:

        miniheap(std::vector<val>);  // inits a miniheap (sorts the values, gets the permutation)

        void incr(idx i);  // increases entry index[i] by 1
        void decr(idx i);  // decreases entry index[i] by 1

        val get_min() {
            return values[0];
        }

        val read(idx i) {
            return values[index[i]];
        }

        bool ge_lex(std::vector<std::tuple<val, idx>> vec);  // checks if values >= vec for lex. order
        // we don't give lex entirely, only (val, idx) tuples of it
        // for neigh_from_point, target t : vec=[{t, t - 1}]
        // for point_from_neigh, target t : vec=[{t, 1}, {t - 1, t - 1}, {t - 2, (t - 1 choose 2)}, ... {1, 1}] 
};



