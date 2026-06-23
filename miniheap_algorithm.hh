
// #include <cstdint>
#include <cstddef>
// #include <cstdint>
#include <sys/types.h>
#include <vector>


using idx = size_t;
using val = u_int32_t;
// we only need small tables in our case (so gain little storage), with not so big values (unless graphs with > 10⁹ nodes)

// NOTE : reconsidering the structure with tables, and beginning to fill from the end ... (padding with 0s in O(1))
// (check this claim; for the moment, merging takes O(n) time)


struct heap_elt {
    idx value_ancestor;  // will be maintained as the farthest ancestor with the same value
    // this will ensure O(1) modifications

    val value;  // value carried by the node
};


class miniheap {
    private:
        std::vector<idx> index;  // this retains a permutation : we only need small values
        std::vector<heap_elt> heap;  // all elements of the heap, in a vector that respects the n -> 2n + 1 / 2 rule
        // the .value_ancestor field will contain the index of the 'oldest' ancestor having the same .value field (may be itself)

        idx size;

        void swap(idx i, idx j);  // for swapping two elements; this is used by incr, decr 
        

    public:

        void incr(idx i); // increases the corresponding entry at idx by 1

        void decr(idx i);  // decreases the corresponding entry at idx by 1

        val get_min();  // returns the minimal value

        void copy_pad0(idx resizing);


};

