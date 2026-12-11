int getTableIndex(float inputData, float inputTable[], unsigned int arraySize)
{
    int index = 0;
 
    while ((inputTable[index] <= inputData) && (index < arraySize - 1))
    { index += 1; }

    // if(index > arraySize - 1)
    // {
    //     try{ throw std::runtime_error("OUT OF BOUNDS INDEX ERROR, DO NOT TRUST THE OUTPUT"); }
    //     catch(const std::exception& e){ std::cout << "Caught: " << e.what() << std::endl; }
    // }

    return index;
}

float getInterpolation(float inputData, float inputTable[], float inputReference[], unsigned int arraySize)
{
    int index = getTableIndex(inputData, inputTable, arraySize);

    if (index <= 0) {
        return inputReference[0];
    }
    
    // slope value that contain degree/volt as the unit
    float m = (inputReference[index] - inputReference[index - 1]) /(inputTable[index] - inputTable[index - 1]);

    float approxVolt = inputData - inputTable[index];
    float approxAngle = m * approxVolt;

    float actualAngle = inputReference[index] + approxAngle;
    
    return actualAngle;
}
