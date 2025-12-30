#pragma once
#include <iostream>
#include <vector>
#include <mutex>
#include <thread>
#include "UTMath.h"

#include "datastructure.hpp"


class antennaPattern {
    public:
	enum mAntennaModel {
		ConstantGain,  // 固定增益
		GaussianBeam,  // 高斯波束
		UniformLinearArray,  // 均匀直线阵
		CosineSquare,  // 余弦平方
		BesselFunction,  // 贝塞尔函数
		SectorBeam  // 扇形波束
	};
	antennaPattern() = default;
	~antennaPattern() = default;

	antennaPattern(double aGain, double aBeamwidth, double aFrequency, double aAZSteeringLoss, double aELSteeringLoss, mAntennaModel aModelType);

    double gain;  // 天线最大增益
    double beamwidth;  // 波束宽度（以弧度为单位）
    double frequency;  // 工作频率（单位：Hz）
    double c = 3e8;  // 光速
	double mAZSteeringLoss;
	double mELSteeringLoss;
	mAntennaModel mModelType;  // 天线模型
	double GetGain(double aAzimuth, double aElevation);

};