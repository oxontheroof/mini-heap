
#include "miniheap.hh"
#include <iostream>
#include <ostream>
#include <vector>

// DO SOME OPERATIONS THEN

void display_vector(std::vector<val> vec) {
    std::cout << "{";
    for (val v : vec) {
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


    

    return 0;

}

