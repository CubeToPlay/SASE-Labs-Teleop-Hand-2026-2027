#include <iostream>
// #include "calculation.hpp"

float volt[] = {0.1, 0.3, 0.4};
float angle[] = {10, 20, 30};


int arraySize = 3;

int getIndex (float inputVolt ){
    int index = 0;
 
    while ((volt[index] <= inputVolt) && (index < arraySize))
    {
        index += 1;
    }
    return index;
}


float getAngle (float inputVolt){
        int index = getIndex(inputVolt);
        // slope value that contain degree/volt as the unit
        float m = (angle[index] - angle[index - 1]) /(volt[index] - volt[index - 1]);

        float approxVolt = inputVolt - volt[index];
        float approxAngle = m * approxVolt;

        float actualAngle = angle[index] + approxAngle;
    

    return actualAngle;
}


int main() {
    float angle = getAngle(0.5);

    std::cout << angle << std::endl;

    return 0;
}