#include "antennaPattern.h"
#include <iostream>
#include <algorithm>
#include <mutex>
#include <cmath>

#define cRAD_PER_DEG 0.01745329
#define cDEG_PER_RAD 57.2957795

antennaPattern::antennaPattern(double aGain, double aBeamwidth, double aFrequency, double aAZSteeringLoss, double aELSteeringLoss, mAntennaModel aModelType)
{
	gain = aGain;
	beamwidth = aBeamwidth;
	frequency = aFrequency;
	mAZSteeringLoss = aAZSteeringLoss;
	mELSteeringLoss = aELSteeringLoss;
    mModelType = aModelType;
}

double antennaPattern::GetGain(double aAzimuth, double aElevation)
{
    double theta = aAzimuth;
    double phi = aElevation;
    double k = 2 * UTMath::cPI * frequency / c;  // 波数
    double lambda = c / frequency;  // 波长
    double lossTheta = mAZSteeringLoss;
    double lossPhi = mELSteeringLoss;
    switch (mModelType) {
    case 0:  // 固定增益方向图模型
	{
		return gain * lossTheta * lossPhi;
	}
    case 1:  // 高斯波束方向图模型
    {
        double exponentTheta = -4 * std::log(2) * (theta / beamwidth) * (theta / beamwidth);
        double exponentPhi = -4 * std::log(2) * (phi / beamwidth) * (phi / beamwidth);
        return gain * std::exp(exponentTheta + exponentPhi) * lossTheta * lossPhi;
    }
    case 2:  // 均匀直线阵方向图模型
    {
        int N = 10;  // 假设阵元数量为 10，可根据需要修改
        double d = lambda / 2;  // 假设阵元间距为半个波长，可根据需要修改
        double arrayFactorTheta = std::sin(N * k * d * std::sin(theta) / 2) / (N * std::sin(k * d * std::sin(theta) / 2));
        double arrayFactorPhi = std::sin(N * k * d * std::sin(phi) / 2) / (N * std::sin(k * d * std::sin(phi) / 2));
        return gain * arrayFactorTheta * arrayFactorPhi * lossTheta * lossPhi;  // 功率与幅度平方成正比
    }
    case 3:  // 余弦平方方向图模型
    {
        return gain * std::cos(theta) * std::cos(theta) * std::cos(phi) * std::cos(phi) * lossTheta * lossPhi;
    }
    case 4:  // 贝塞尔函数方向图模型
    {
        double a = 1.0;  // 假设圆形口径半径为 1.0，可根据需要修改
        //c++17
        //double besselValueTheta = std::cyl_bessel_j(1.0, k * a * std::sin(theta)) / (k * a * std::sin(theta));
        //double besselValuePhi = std::cyl_bessel_j(1.0, k * a * std::sin(phi)) / (k * a * std::sin(phi));
        //return gain * besselValueTheta * besselValuePhi * lossTheta * lossPhi;  // 功率与幅度平方成正比
        return gain * lossTheta * lossPhi;  // 功率与幅度平方成正比
    }
    case 5:  // 扇形波束方向图模型
    {
        double thetaStart = -UTMath::cPI / 4;  // 扇形起始角度，可根据需要修改
        double thetaEnd = UTMath::cPI / 4;  // 扇形结束角度，可根据需要修改
        double phiStart = -UTMath::cPI / 4;  // 扇形起始角度，可根据需要修改
        double phiEnd = UTMath::cPI / 4;  // 扇形结束角度，可根据需要修改
        if ((theta >= thetaStart && theta <= thetaEnd) && (phi >= phiStart && phi <= phiEnd)) {
            return gain * lossTheta * lossPhi;
        }
        else {
            return 0;
        }
    }
    default:
        std::cerr << "Invalid model selection." << std::endl;
        return 0;
    }
}