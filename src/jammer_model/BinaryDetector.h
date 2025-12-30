#pragma once

class BinaryDetector {
    public:
    BinaryDetector() { mDetectionThreshold = 3.0; };
    BinaryDetector(double aDetectionThreshold) :mDetectionThreshold(aDetectionThreshold) {}
    ~BinaryDetector() = default;

    double ComputeProbabilityOfDetection(double aSNR);
    double mDetectionThreshold;

};