#include <iostream>
#include "subvector.hpp"


int main(void)
{
    Subvector<int> vec;
    for (int i = 0; i < 10; ++i) {
        vec.append(i);
    }

    std::cout << "Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;

    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << " ";
    }
    std::cout << std::endl;

    vec.shrink_to_fit();
    std::cout << "After shrink_to_fit - Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;

    vec.pop();
    std::cout << "After pop - Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;

    Subvector<int> vec_copy = vec;

    vec.clear();
    std::cout << "After clear - Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;

    std::cout << "Copied vector - Size: " << vec_copy.size() << ", Capacity: " << vec_copy.capacity() << std::endl;
    for (size_t i = 0; i < vec_copy.size(); ++i) {
        std::cout << vec_copy[i] << " ";
    }
    std::cout << std::endl;

    vec = std::move(vec_copy);
    std::cout << "After move - Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << " ";
    }
    std::cout << std::endl;
    

    return 0;
}