
#include "miniheap.hh"
#include <iostream>
#include <ostream>
#include <vector>

// DO SOME OPERATIONS THEN

// displays a vector of values
template <typename T> void display_vector(std::vector<T> vec) {
    std::cout << "{";
    for (T v : vec) {
        std::cout << v << " "; 
    }
    std::cout << "}" << std::endl;
}


int main() {

    std::vector<val> initial_vec(8, 5);
    initial_vec[0] = 0; 
    initial_vec[1] = 1;
    initial_vec[2] = 1;
    initial_vec[3] = 4;

    display_vector(initial_vec);

    boundkeeping_vector bv(initial_vec, 4);

    bv.display();

    bv.incr(0); 
    bv.incr(0); 
    bv.incr(0); 
    std::cout << "Increased 3 times the 0th" << std::endl;
    
    bv.display();

    bv.incr(0); 
    bv.incr(0); 
    bv.incr(0); 
    std::cout << "Now, should have 3 -> 6 ...\n" << std::endl;
    
    bv.display();

    bv.decr(3);
    std::cout << "... and 4 -> 3" << std::endl;
    
    bv.display();

    return 0;

}

