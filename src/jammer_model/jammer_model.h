#pragma once

#ifdef _WIN32
#include <Windows.h>
#include <atlbase.h>
#include <atlwin.h>
#else
#include <dlfcn.h>
#endif
#include <string>
#include <unordered_map>
#include <any>
using namespace std;
#include "csmodel_base.h"
#include "common_struct.h"
#include "jammer_model_export.h"
#include "ew_jammer_model.h"


#include <vector>

extern "C" {
	JAMMER_MODEL_EXPORT CSModelObject* CreateModelObject();
	JAMMER_MODEL_EXPORT void DestroyMemory(void* mem, bool is_array);
}

// 空空导弹模型
class jammer_model : public CSModelObject {
public:

	jammer_model() = default;
	~jammer_model() = default;
	// 初始化
	virtual bool Init(const std::unordered_map<std::string, std::any>& value)
		override;
	// 单步运算 time 应推进的步长(ms)
	virtual bool Tick(double time) override;
	// 获取输入参数
	//干扰机输入需包含对方雷达的参数、己方干扰机参数（发射机）
	virtual bool SetInput(const std::unordered_map<std::string, std::any>& value)
		override;
	// 对外部输出模型参数
	//输出参数包含干扰功率和电子战因子参数集
	virtual std::unordered_map<std::string, std::any>* GetOutput() override;



	// 模型动态库(dll/so)所在路径
	std::string library_dir_;

	class InitParams final :public CSParamBase {
		public:
		virtual CSValueMap ToValueMap() override {
			CSValueMap value;
			value.emplace("init_longitude", init_longitude);
			value.emplace("init_latitude", init_latitude);
			value.emplace("init_altitude", init_altitude);
			value.emplace("init_speed_mod", init_speed_mod);
			value.emplace("init_pitch", init_pitch);
			value.emplace("init_yaw", init_yaw);
			value.emplace("init_load_plane_id", init_load_plane_id);
			return value;
		}
		virtual void FromValueMap(CSValueMap& value) override {
			for (auto& it : value) {
				if (it.first == "init_longitude") init_longitude = std::any_cast<double>(it.second);
				if (it.first == "init_latitude") init_latitude = std::any_cast<double>(it.second);
				if (it.first == "init_altitude") init_altitude = std::any_cast<double>(it.second);
				if (it.first == "init_speed_mod") init_speed_mod = std::any_cast<double>(it.second);
				if (it.first == "init_pitch") init_pitch = std::any_cast<double>(it.second);
				if (it.first == "init_yaw") init_yaw = std::any_cast<double>(it.second);
				if (it.first == "init_load_plane_id") init_load_plane_id = std::any_cast<uint64_t>(it.second);
			}
		}
		double init_longitude;
		double init_latitude;
		double init_altitude;
		double init_speed_mod;
		double init_pitch;
		double init_yaw;
		uint64_t init_load_plane_id;

	};
	InitParams radar_init_params_;

	//雷达配置参数
	//struct EquipDataParams {
	//	//天线
	//	double frequency;
	//	myAntenna::ScanMode scan_mode;
	//	myAntenna::EBS_Mode ebs_mode;
	//	myAntenna::ScanStabilization scan_stabilization;
	//	double min_rang;
	//	double max_range;
	//	double min_azScan;
	//	double max_azScan;
	//	double min_elScan;
	//	double max_elScan;
	//	double ebs_azSteeringLimit;
	//	double ebs_elSteeringLimit;
	//	double ebs_azLossExponent;
	//	double ebs_elLossExponent;
	//	double AZSteeringLoss;
	//	double ELSteeringLoss;
	//	double min_altitude;
	//	double max_altitude;
	//	//天线增益图
	//	double gain;
	//	double beam_width;
	//	antennaPattern::mAntennaModel pattern_type;
	//	//检测器
	//	double threshold;
	//	double pd;
	//	bool isUseSwerling;
	//	bool isUseSwerlingTable;
	//	double Pfa;
	//	double NumberOfPulsesIntergrated;
	//	//发射机
	//	double peek_power;
	//	double DC;
	//	double trans_beam_tilt;
	//	double pulse_compression_ration;
	//	double PRI;
	//	double pulse_width;
	//	double trans_internal_loss;
	//	//接收机
	//	double recei_frequency;
	//	double bandwidth;
	//	double recei_beam_tilt;
	//	double recei_internal_loss;
	//	double noise_power;
	//	int hits_to_establish_track_m;
	//	int hits_to_establish_track_n;
	//};

	//雷达配置参数
	class EquipDataParams final : public CSParamBase {
		public:
		virtual CSValueMap ToValueMap() override {
			CSValueMap value;
			value.emplace("frequency", frequency);

			value.emplace("scan_mode", static_cast<int>(scan_mode));
			value.emplace("ebs_mode", static_cast<int> (ebs_mode));
			value.emplace("scan_stabilization", static_cast<int>(scan_stabilization));
			value.emplace("min_rang", min_rang);
			value.emplace("max_range", max_range);
			value.emplace("min_azScan", min_azScan);
			value.emplace("max_azScan", max_azScan);
			value.emplace("min_elScan", min_elScan);
			value.emplace("max_elScan", max_elScan);
			value.emplace("ebs_azSteeringLimit", ebs_azSteeringLimit);
			value.emplace("ebs_elSteeringLimit", ebs_elSteeringLimit);
			value.emplace("ebs_azLossExponent", ebs_azLossExponent);
			value.emplace("ebs_elLossExponent", ebs_elLossExponent);
			value.emplace("AZSteeringLoss", AZSteeringLoss);
			value.emplace("ELSteeringLoss", ELSteeringLoss);
			value.emplace("min_altitude", min_altitude);
			value.emplace("max_altitude", max_altitude);
			value.emplace("gain", gain);
			value.emplace("beam_width", beam_width);
			value.emplace("pattern_type", static_cast<int>(pattern_type));
			value.emplace("threshold", threshold);
			value.emplace("pd", pd);
			value.emplace("isUseSwerling", isUseSwerling);
			value.emplace("isUseSwerlingTable", isUseSwerlingTable);
			value.emplace("Pfa", Pfa);
			value.emplace("NumberOfPulsesIntergrated", NumberOfPulsesIntergrated);
			value.emplace("peek_power", peek_power);
			value.emplace("DC", DC);
			value.emplace("trans_beam_tilt", trans_beam_tilt);
			value.emplace("pulse_compression_ration", pulse_compression_ration);
			value.emplace("PRI", PRI);
			value.emplace("pulse_width", pulse_width);
			value.emplace("trans_internal_loss", trans_internal_loss);
			value.emplace("recei_frequency", recei_frequency);
			value.emplace("bandwidth", bandwidth);
			value.emplace("recei_beam_tilt", recei_beam_tilt);
			value.emplace("recei_internal_loss", recei_internal_loss);
			value.emplace("noise_power", noise_power);
			value.emplace("hits_to_establish_track_m", hits_to_establish_track_m);
			value.emplace("hits_to_establish_track_n", hits_to_establish_track_n);
			return value;
		}
		virtual void FromValueMap(CSValueMap& value) override {
			for (auto& it : value) {
				if (it.first == "frequency") frequency = std::any_cast<double>(it.second);
				if (it.first == "scan_mode") {
					int tmp = std::any_cast<int>(it.second);
					scan_mode = static_cast<myAntenna::ScanMode>(tmp);
				}

				if (it.first == "ebs_mode") {
					int tmp = std::any_cast<int>(it.second);
					ebs_mode = static_cast<myAntenna::EBS_Mode>(tmp);
				}
				if (it.first == "scan_stabilization") {
					int tmp = std::any_cast<int>(it.second);
					scan_stabilization = static_cast<myAntenna::ScanStabilization>(tmp);
				}
				if (it.first == "min_rang") min_rang = std::any_cast<double>(it.second);
				if (it.first == "max_range") max_range = std::any_cast<double>(it.second);
				if (it.first == "min_azScan") min_azScan = std::any_cast<double>(it.second);
				if (it.first == "max_azScan") max_azScan = std::any_cast<double>(it.second);
				if (it.first == "min_elScan") min_elScan = std::any_cast<double>(it.second);
				if (it.first == "max_elScan") max_elScan = std::any_cast<double>(it.second);
				if (it.first == "ebs_azSteeringLimit") ebs_azSteeringLimit = std::any_cast<double>(it.second);
				if (it.first == "ebs_elSteeringLimit") ebs_elSteeringLimit = std::any_cast<double>(it.second);
				if (it.first == "ebs_azLossExponent") ebs_azLossExponent = std::any_cast<double>(it.second);
				if (it.first == "ebs_elLossExponent") ebs_elLossExponent = std::any_cast<double>(it.second);
				if (it.first == "AZSteeringLoss") AZSteeringLoss = std::any_cast<double>(it.second);
				if (it.first == "ELSteeringLoss") ELSteeringLoss = std::any_cast<double>(it.second);
				if (it.first == "min_altitude") min_altitude = std::any_cast<double>(it.second);
				if (it.first == "max_altitude") max_altitude = std::any_cast<double>(it.second);
				if (it.first == "gain") gain = std::any_cast<double>(it.second);
				if (it.first == "beam_width") beam_width = std::any_cast<double>(it.second);
				if (it.first == "pattern_type") {
					int tmp = std::any_cast<int>(it.second);
					pattern_type = static_cast<antennaPattern::mAntennaModel>(tmp);
				}
				if (it.first == "threshold") threshold = std::any_cast<double>(it.second);
				if (it.first == "pd") pd = std::any_cast<double>(it.second);
				if (it.first == "isUseSwerling") isUseSwerling = std::any_cast<bool>(it.second);
				if (it.first == "isUseSwerlingTable") isUseSwerlingTable = std::any_cast<bool>(it.second);
				if (it.first == "Pfa") Pfa = std::any_cast<double>(it.second);
				if (it.first == "NumberOfPulsesIntergrated") NumberOfPulsesIntergrated = std::any_cast<double>(it.second);
				if (it.first == "peek_power") peek_power = std::any_cast<double>(it.second);
				if (it.first == "DC") DC = std::any_cast<double>(it.second);
				if (it.first == "trans_beam_tilt") trans_beam_tilt = std::any_cast<double>(it.second);
				if (it.first == "pulse_compression_ration") pulse_compression_ration = std::any_cast<double>(it.second);
				if (it.first == "PRI") PRI = std::any_cast<double>(it.second);
				if (it.first == "pulse_width") pulse_width = std::any_cast<double>(it.second);
				if (it.first == "trans_internal_loss") trans_internal_loss = std::any_cast<double>(it.second);
				if (it.first == "recei_frequency") recei_frequency = std::any_cast<double>(it.second);
				if (it.first == "bandwidth") bandwidth = std::any_cast<double>(it.second);
				if (it.first == "recei_beam_tilt") recei_beam_tilt = std::any_cast<double>(it.second);
				if (it.first == "recei_internal_loss") recei_internal_loss = std::any_cast<double>(it.second);
				if (it.first == "noise_power") noise_power = std::any_cast<double>(it.second);
				if (it.first == "hits_to_establish_track_m") hits_to_establish_track_m = std::any_cast<int>(it.second);
				if (it.first == "hits_to_establish_track_n") hits_to_establish_track_n = std::any_cast<int>(it.second);

			}
		}
		//天线
		double frequency;
		myAntenna::ScanMode scan_mode;
		myAntenna::EBS_Mode ebs_mode;
		myAntenna::ScanStabilization scan_stabilization;
		double min_rang;
		double max_range;
		double min_azScan;
		double max_azScan;
		double min_elScan;
		double max_elScan;
		double ebs_azSteeringLimit;
		double ebs_elSteeringLimit;
		double ebs_azLossExponent;
		double ebs_elLossExponent;
		double AZSteeringLoss;
		double ELSteeringLoss;
		double min_altitude;
		double max_altitude;
		//天线增益图
		double gain;
		double beam_width;
		antennaPattern::mAntennaModel pattern_type;
		//检测器
		double threshold;
		double pd;
		bool isUseSwerling;
		bool isUseSwerlingTable;
		double Pfa;
		double NumberOfPulsesIntergrated;
		//发射机
		double peek_power;
		double DC;
		double trans_beam_tilt;
		double pulse_compression_ration;
		double PRI;
		double pulse_width;
		double trans_internal_loss;
		//接收机
		double recei_frequency;
		double bandwidth;
		double recei_beam_tilt;
		double recei_internal_loss;
		double noise_power;
		int hits_to_establish_track_m;
		int hits_to_establish_track_n;
	};
	EquipDataParams radar_equip_data_;
	EquipDataParams jammer_equip_data_;


	ew_jammer_model mJammer;

	vector<EntityOutputInfo> inputs_;
	vector<Target> mTargetsList;
	EntityOutputInfo mJammerInfo;
	EntityOutputInfo mVictimRadarInfo;

	//干扰机
	double mJammerPower;


	vector<detectResults> mResults;
private:

	bool initJammerParams();
	bool initVictimReceiverParams();
	bool ParseEquipDataXml(std::string file_path, EquipDataParams& parse_data);

};
