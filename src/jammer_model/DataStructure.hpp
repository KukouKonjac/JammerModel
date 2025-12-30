#pragma once
#include <vector>
#include<string>
#include <any>
#include"Vector3.hpp"
#include "UTMath.h"
#include "UTAlgorithm.hpp"
#include "UtTypeTraits.hpp"
#include "Coord.h"
#include "common_struct.h"

enum EntityType {
	missile = 1,
	jet,
	largeFighter,
	midBomb,
	largeJet,
	smallBoat,
	smallShip,
	largeShip,
	car,
};

struct entityInfo {
	vector3 position;
	vector3 velocity;
	vector3 attitude;
	bool isMasking;


};

//struct detectResults {
//	EntityOutputInfo entityInfo;
//	uint64_t id;
//	uint64_t side;
//	
//
//	double distance;
//	bool detected;
//	double SNR;
//	EntityType entityTypee;
//};

class detectResults final : public CSParamBase {
	public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("EntityOutputInfo", entityInfo.ToValueMap());
		value.emplace("id", id);
		value.emplace("side", side);
		value.emplace("ReceivedPower", ReceivedPower);
		value.emplace("ReceivedNoise", ReceivedNoise);
		value.emplace("distance", distance);
		value.emplace("detected", detected);
		value.emplace("SNR", SNR);
		int tmp = static_cast<int>(entityTypee);
		value.emplace("entityTypee", tmp);
		return value;
	}
	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "EntityOutputInfo") entityInfo.FromValueMap(std::any_cast<CSValueMap>(it.second));
			else if (it.first == "id") id = std::any_cast<uint64_t>(it.second);
			else if (it.first == "side") side = std::any_cast<uint64_t>(it.second);
			else if (it.first == "ReceivedPower") ReceivedPower = std::any_cast<double>(it.second);
			else if (it.first == "ReceivedNoise") ReceivedNoise = std::any_cast<double>(it.second);
			else if (it.first == "distance") distance = std::any_cast<double>(it.second);
			else if (it.first == "detected") detected = std::any_cast<bool>(it.second);
			else if (it.first == "SNR") SNR = std::any_cast<double>(it.second);
			else if (it.first == "entityTypee") entityTypee = static_cast<EntityType>(std::any_cast<int>(it.second));
		}
		return;
	}
	EntityOutputInfo entityInfo;
	uint64_t id;
	uint64_t side;

	double ReceivedPower;
	double ReceivedNoise;
	double distance;
	bool detected;
	double SNR;
	EntityType entityTypee;
};