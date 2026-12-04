# sample data set 1 (less accuracy because less data)
adcVals1 = [2400, 2432, 2463, 2495, 2526, 2558, 2589, 2621, 2653, 2684, 2716, 2747, 2779, 2811, 2842, 2874, 2905, 2937, 2968, 3000]
thetaVals1 = [0, 9, 19, 28, 38, 47, 57, 66, 76, 85, 95, 104, 114, 123, 133, 142, 152, 161, 171, 180]

# sample data set 2 (more accuracy because more data)
adcVals2 = [2400, 2412, 2424, 2437, 2449, 2461, 2473, 2486, 2498, 2510,
            2522, 2535, 2547, 2559, 2571, 2584, 2596, 2608, 2620, 2633,
            2645, 2657, 2669, 2682, 2694, 2706, 2718, 2731, 2743, 2755,
            2767, 2780, 2792, 2804, 2816, 2829, 2841, 2853, 2865, 2878,
            2890, 2902, 2914, 2927, 2939, 2951, 2963, 2976, 2988, 3000]
thetaVals2 = [0, 4, 7, 11, 15, 18, 22, 26, 29, 33,
              37, 40, 44, 48, 51, 55, 59, 62, 66, 70,
              73, 77, 81, 84, 88, 92, 96, 99, 103, 107,
              110, 114, 118, 121, 125, 129, 132, 136, 140, 143,
              147, 151, 154, 158, 162, 165, 169, 173, 176, 180]


# functions
def getDataTableIndex(adcVal, adcValsDataTable):
    index = 0
 
    while((adcValsDataTable[index] <= adcVal) and (index < len(adcValsDataTable) - 1)):
        index += 1
    print(index)
    return index

def getTheta(adcVal, adcValsDataTable, thetaValsDataTable):
    index = getDataTableIndex(adcVal, adcValsDataTable)
    
    # slope value that contain degree/volt as the unit
    m = (thetaValsDataTable[index] - thetaValsDataTable[index - 1]) / (adcValsDataTable[index] - adcValsDataTable[index - 1])
    print(m)
    approxADCval = adcVal - adcValsDataTable[index]
    print(approxADCval)
    approxAngle = m * approxADCval
    print(approxAngle)

    actualAngle = thetaValsDataTable[index] + approxAngle
    return actualAngle
    

# Main
while(True):
    userADCinput = int(input("input a sample ADC value (2400-3000): "))
    print("Theta corresponding to ADC value of", end=" ")
    print(userADCinput, end=" is: ")
    print(getTheta(userADCinput, adcVals2, thetaVals2), "degrees")
    print("------------------------------------------------------------")
