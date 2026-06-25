
// #include <cstdint>
#include <cassert>
#include <cstddef>
// #include <cstdint>
#include <sys/types.h>
#include <tuple>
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



class miniheap_naive {
    private:
        std::vector<idx> index;  // this retains a permutation : we only need small values
        std::vector<val> values;  // all elements of the heap, in a vector that respects the n -> 2n + 1 / 2 rule

        // not in the naive version
        // std::vector<idx**> value_ancestors;
        // the value_ancestor field will contain the index of the 'oldest' ancestor having the same value field (may be itself)
        // hmm... check things with the pointers, because they can be duplicated 

        idx size;

        void swap(idx i, idx j);  // for swapping two elements; this is used by incr, decr 
        

    public:

        void incr(idx i); // increases the corresponding entry at i by 1

        void decr(idx i) { // decreases the corresponding entry at i by 1
            values[index[i]] -= 1;
            idx j = i;
            while (j > 0 && values[j >> 1] > values[j]) {
                swap(j, j >> 1);
                j >>= 1;
            }
        }
        // in not-naive : first swap with the value_ancestor; then, update the pointers to childs if necessary


        val get_min() {  // returns the minimal value
            return values[0];
        }  


        val read(idx i) { // reads the corresponding entry at i
            return values[index[i]];
        } 

        miniheap_naive copy_double_pad0();  // returns a copy of the heap, of double size, and filled with 0s


};


class miniheap {
    // new idea : store a fixed-size sorted vector, and retain intervals of indexes
    private:
        std::vector<val> values;  // maintained as a sorted vector
        std::vector<idx> index;  // maintained as the permutation of entries
        std::vector<std::tuple<idx, idx>> intervals;

        void swap(idx i, idx j);  // swaps the indexes

    public:


        void incr(idx i);  // increases the corresponding entry by 1, according index
        void decr(idx i);  // decreases the corresponding entry by 1, according index

        val get_min() {
            return values[0];
        }

        val read(idx i) {
            return values[index[i]];
        }

        miniheap unsafe_copy_double_pad0();  
};


// a more minimal but powerful class of vector : we only keep track of the comparison to a fixed bound
class boundkeeping_vector {

    private:
        idx total_size;  // the total number elements that can be contained 
        val bound;  // we are interested only in knowing how many elements are < bound ...
        
        std::vector<idx> index;  // correspondance of entries 
        // TODO : make it copyable with insert to go faster
        
        // A) 2 vectors of size total_size each (at the copy moment, lower should be empty)
        // std::vector<val> lower;  // elements that are < bound
        // std::vector<val> greater_or_equal;  // elements that are >= bound
        
        // B) maybe : a single vector (total_size), and some index retaining the place of the first element that is >= bound
        std::vector<val> values;
        idx bound_index;


        // micro-improvement : no call, copy this in incr
        void swap(idx i, idx j) { // this swaps the index ... and we also want the values to be swapped !
            // looks much, but 1) makes few [] operations than 2 swaps, 2) is not called each time
            idx idxi = index[i];
            idx idxj = index[j];

            val tmp = values[idxi];
            values[idxi] = values[idxj];
            values[idxj] = tmp;

            index[i] = idxj;
            index[j] = idxi;
        }

    public:

        bool is_min_too_low() {
            return (bound_index > 0);  // there's at least one (bound_index) element(s) below bound
        }

        val read(idx i) {  // reading corresponding entry
            return values[index[i]];
        }

        // room for micro-improvement
        void incr(idx i) {  // increasing corresponding entry
            ++values[index[i]];
            if (values[index[i]] == bound) {
                // only case when there's something to do; then bound_index > 0 must be decremented
                --bound_index;
                swap(i, bound_index);
            }
        }

        // same
        void decr(idx i) {  // decreasing corresponding entry
            values[index[i]]--;
            if (values[index[i]] == bound - 1) {
                // only case when there's something to do; then bound_index must be incremented
                swap(i, bound_index);
                ++bound_index;
            }
        }

        boundkeeping_vector safe_copy_pad0(val new_bound);  // copies the content for a new array with bound new_bound
        // assumptions in the VC-dim case : new_bound < bound, bound_index == 0 at copy, total_size *= 2
        // so : purely copy array, but index has to be changed ... this is annoying (not so fast)

        // pure initialisation for empty set and n vertices
        boundkeeping_vector(val n, val bnd) : 
            bound(bnd),
            total_size(1),
            bound_index(0),
            index(1, 0),
            values(1, n)
            {}

        boundkeeping_vector(boundkeeping_vector& bv) {/* TODO */}

        boundkeeping_vector(std::vector<val> from_vector, val from_bound) :
            bound(from_bound),
            total_size(from_vector.size()),
            bound_index(0), // tmp value !
            index(from_vector.size(), 0), // tmp value !
            values(from_vector)
             {
                for (int i = 0; i < total_size; ++i) {
                    index[i] = i;
                }

             }

        void check_structure() {
            // just a debug function to see if it works
            for (int i = 0; i < bound_index; ++i) {
                assert(values[i] < bound);
            }
            
            for (int i = bound_index; i < total_size; ++i) {
                assert(values[i] < bound);
            }
            // then something with indexes
        }

};



