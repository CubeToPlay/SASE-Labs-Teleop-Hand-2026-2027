float volt[] = {0.1, 0.3, 0.4};
float angle[] = {10, 20, 30};

int arraySize = 3;

int getIndex (float inputVolt )
{
    int index = 0;
 
    while ((volt[index] <= inputVolt) && (index < arraySize - 1))
    { index += 1; }

    if(index > arraySize - 1)
    {
        try{ throw std::runtime_error("OUT OF BOUNDS INDEX ERROR, DO NOT TRUST THE OUTPUT"); }
        catch(const std::exception& e){ std::cout << "Caught: " << e.what() << std::endl; }
    }

    return index;
}


float getAngle (float inputVolt)
{
        int index = getIndex(inputVolt);
        // slope value that contain degree/volt as the unit
        float m = (angle[index] - angle[index - 1]) /(volt[index] - volt[index - 1]);

        float approxVolt = inputVolt - volt[index];
        float approxAngle = m * approxVolt;

        float actualAngle = angle[index] + approxAngle;
    
    return actualAngle;
}
