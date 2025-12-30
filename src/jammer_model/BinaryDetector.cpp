#include "BinaryDetector.h"

double BinaryDetector::ComputeProbabilityOfDetection(double aSNR) {
    double probabilityOfDetection = 1;
    if (aSNR > mDetectionThreshold) {
        probabilityOfDetection = 1;
    }
    else {
        probabilityOfDetection = 0;
    }
    return probabilityOfDetection;
}
