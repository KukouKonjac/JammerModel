#pragma once
#include "common_struct.h"
#include "radarSignature.h"
class Target
{
	public:
	Target()=default;
	~Target() = default;
	public:
	EntityOutputInfo mEntityOutputInfo;
	radarSignature mRadarSignature;
	bool isMasking;
	EntityType EntityTypee;

};

