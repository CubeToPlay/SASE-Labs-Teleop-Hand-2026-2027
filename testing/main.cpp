#include <iostream>
#include "../utils/calculation.hpp"
// #include "../utils/structures.hpp"


float inputVoltages[] = {2400, 2412, 2424, 2437, 2449, 2461, 2473, 2486, 2498, 2510,
            2522, 2535, 2547, 2559, 2571, 2584, 2596, 2608, 2620, 2633,
            2645, 2657, 2669, 2682, 2694, 2706, 2718, 2731, 2743, 2755,
            2767, 2780, 2792, 2804, 2816, 2829, 2841, 2853, 2865, 2878,
            2890, 2902, 2914, 2927, 2939, 2951, 2963, 2976, 2988, 3000};
float angleList[] = {0, 4, 7, 11, 15, 18, 22, 26, 29, 33,
              37, 40, 44, 48, 51, 55, 59, 62, 66, 70,
              73, 77, 81, 84, 88, 92, 96, 99, 103, 107,
              110, 114, 118, 121, 125, 129, 132, 136, 140, 143,
              147, 151, 154, 158, 162, 165, 169, 173, 176, 180};

int main() 
{
    float angle = getInterpolation(2500, inputVoltages, angleList, 50);
    std::cout << angle << std::endl;
    angle = getInterpolation(3000, inputVoltages, angleList, 50);
    std::cout << angle << std::endl;


    return 0;
}