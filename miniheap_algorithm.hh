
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

// note : swap can be very fast, we store int, and are only interested in the min ... just modify the index !
// also, think about storing a large table (size n) and making pointers in function of the value, with the heap being just a sorted list (retain intervals ...)

// another possibility : if going throug ancesters (with >>) is fast (1-indexed), decr can be log(log(n)) with dicho
// suggestion for going down ? seems difficult

// do a first naive version ...


class miniheap_naive {
    // TODO
};


class miniheap_table {
    // much better idea : store only a sorted table ... 
};



class miniheap {
    private:
        std::vector<idx> index;  // this retains a permutation : we only need small values
        std::vector<val> values;  // all elements of the heap, in a vector that respects the n -> 2n + 1 / 2 rule

        std::vector<idx**> value_ancestors;
        // the value_ancestor field will contain the index of the 'oldest' ancestor having the same value field (may be itself)
        // hmm... check things with the pointers, because they can be ducplicated 

        idx size;

        void swap(idx i, idx j);  // for swapping two elements; this is used by incr, decr 
        

    public:

        void incr(idx i); // increases the corresponding entry at i by 1

        void decr(idx i);  // decreases the corresponding entry at i by 1
        // first, swap with the value_ancestor; then, update the pointers to childs if necessary

        val get_min();  // returns the minimal value

        val read(idx i);  // reads the corresponding entry at i

        miniheap copy_double_pad0();  // returns a copy of the heap, of double size, and filled with 0s


};

