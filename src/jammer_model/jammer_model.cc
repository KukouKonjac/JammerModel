#include "jammer_model.h"
#include "rapidxml-1.13/rapidxml.hpp"
#include "rapidxml-1.13/rapidxml_utils.hpp"
#include "rapidxml-1.13/rapidxml_print.hpp"
#include <sstream>

using namespace std;

bool jammer_model::Init(
	const std::unordered_map<std::string, std::any>& value
) {
	// library_dir_ = 模型动态库(dll/so)的绝对路径
	// 所有模型依赖项都从library_dir_下访问
	// 例如 模型依赖项包括了A.json以及B/C.csv (B为文件夹)
	// 则 A.json文件路径为library_dir_ + "A.json"
	// C.csv文件路径为library_dir_ + "B/C.csv"
#ifdef _WIN32
	HMODULE module_instance = _AtlBaseModule.GetModuleInstance();
	char dll_path[MAX_PATH] = { 0 };
	GetModuleFileNameA(module_instance, dll_path, _countof(dll_path));
	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char ext[_MAX_EXT];
	_splitpath_s(dll_path, drive, dir, fname, ext);
	library_dir_ = drive + std::string(dir) ;
	//library_dir_ = "F:\\A_code\\aamissilemodel-upper\\builder64\\output\\bin\\RelWithDebInfo\\models\\test-model-id\\jammer_model.dll";
#else
	Dl_info dl_info;
	CSModelObject* (*p)() = &CreateModelObject;
	if (0 != dladdr((void*)(p), &dl_info)) {
		library_dir_ = std::string(dl_info.dli_fname);
		library_dir_ = library_dir_.substr(0, library_dir_.find_last_of('/'));
		library_dir_ += "/";
	}
#endif

	if (auto it = value.find("init_longitude"); it != value.end()) {
		radar_init_params_.init_longitude = any_cast<double>(it->second);
	}
	if (auto it = value.find("init_latitude"); it != value.end()) {
		radar_init_params_.init_latitude = any_cast<double>(it->second);
	}
	if (auto it = value.find("init_altitude"); it != value.end()) {
		radar_init_params_.init_altitude = any_cast<double>(it->second);
	}
	if (auto it = value.find("init_speed_mod"); it != value.end()) {
		radar_init_params_.init_speed_mod = any_cast<double>(it->second);
	}
	if (auto it = value.find("init_pitch"); it != value.end()) {
		radar_init_params_.init_pitch = any_cast<double>(it->second);
	}
	if (auto it = value.find("init_yaw"); it != value.end()) {
		radar_init_params_.init_yaw = any_cast<double>(it->second);
	}
	if (auto it = value.find("init_load_plane_id"); it != value.end()) {
		radar_init_params_.init_load_plane_id = any_cast<uint64_t>(it->second);
	}
	mJammer.mPosInfo.x = radar_init_params_.init_longitude;
	mJammer.mPosInfo.y = radar_init_params_.init_latitude;
	mJammer.mPosInfo.z = radar_init_params_.init_altitude;
	mJammer.mRadarAngleV={radar_init_params_.init_pitch,radar_init_params_.init_yaw,0};
	mJammer.mTrans.position = mJammer.mPosInfo;
	mJammer.mRecei.position = mJammer.mPosInfo;

	string data_file_path = library_dir_ + "equip_data.xml";
	if (!ParseEquipDataXml(data_file_path, jammer_equip_data_)) {
		state_ = CSInstanceState::IS_ERROR;
		return false;
	}


	//初始状态认为一致
	jammer_equip_data_= radar_equip_data_;
	//初始化雷达
	if (!initJammerParams()) {
		state_ = CSInstanceState::IS_ERROR;
		return false;
	}
	if (!initVictimReceiverParams()) {
		state_ = CSInstanceState::IS_ERROR;
		return false;
	}

	state_ = CSInstanceState::IS_INITIALIZED;
	//WriteLog("jammer_model model Init", 1);
	return true;
}

bool jammer_model::Tick(double time) {
	params_.clear();

	if (GetState() == CSInstanceState::IS_DESTROYED) {
		return true;
	}
	mJammerPower = mJammer.calculateJammerPower(mJammer.mTrans,mJammer.mRecei);
	//mResults = mJammer.AttempToDetect(mTargetsList, mJammer.mTrans, mJammer.mRecei);
	
	return true;
}

	

bool jammer_model::SetInput(
	const std::unordered_map<std::string, std::any>& value
) {
	//干扰机位置信息
	if (auto it = value.find("JammerInfo"); it != value.end()) {
		auto t_PlaneInfo = std::any_cast<CSValueMap>(it->second);
		mJammerInfo.FromValueMap(t_PlaneInfo);
		mJammer.mPosInfo.x = mJammerInfo.entity_motion_state.PositionInfo.longitude;
		mJammer.mPosInfo.y = mJammerInfo.entity_motion_state.PositionInfo.latitude;
		mJammer.mPosInfo.z = mJammerInfo.entity_motion_state.PositionInfo.altitude;
		mJammer.mRadarAngleV = { radar_init_params_.init_pitch,radar_init_params_.init_yaw,0 };
		mJammer.mTrans.position = mJammer.mPosInfo;
		mJammer.mRecei.position = mJammer.mPosInfo;
		mJammer.mTrans.position = { mJammerInfo.entity_motion_state.PositionInfo.longitude,mJammerInfo.entity_motion_state.PositionInfo.latitude,mJammerInfo.entity_motion_state.PositionInfo.altitude };
		//mJammer.mRecei.position = { mJammerInfo.entity_motion_state.PositionInfo.longitude,mJammerInfo.entity_motion_state.PositionInfo.latitude,mJammerInfo.entity_motion_state.PositionInfo.altitude };
		mJammer.mPosInfo = { mJammerInfo.entity_motion_state.PositionInfo.longitude,mJammerInfo.entity_motion_state.PositionInfo.latitude,mJammerInfo.entity_motion_state.PositionInfo.altitude };
	}
	//干扰目标雷达位置信息
	if (auto it = value.find("RadarInfo"); it != value.end()) {
		auto t_PlaneInfo = std::any_cast<CSValueMap>(it->second);
		mVictimRadarInfo.FromValueMap(t_PlaneInfo);
		mJammer.mRecei.position = { mVictimRadarInfo.entity_motion_state.PositionInfo.longitude,mVictimRadarInfo.entity_motion_state.PositionInfo.latitude,mVictimRadarInfo.entity_motion_state.PositionInfo.altitude };
	}
	if (auto it = value.find("VictimRadarParams"); it != value.end()) {
		auto tmp = std::any_cast<CSValueMap>(it->second);
		radar_equip_data_.FromValueMap(tmp);
		initVictimReceiverParams();
	}
	if (auto it = value.find("JammerParas"); it != value.end()) {
		auto tmp = std::any_cast<CSValueMap>(it->second);
		jammer_equip_data_.FromValueMap(tmp);
		initJammerParams();
	}
	if (auto it = value.find("TargetList"); it != value.end()) {
		EntityOutputInfo tmp_TargetInfo_;
		auto tmp = std::any_cast<CSValueMap>(it->second);
		tmp_TargetInfo_.FromValueMap(tmp);
		inputs_.emplace_back(tmp_TargetInfo_);
		Target tmpTgt;
		tmpTgt.EntityTypee = jet;
		tmpTgt.mEntityOutputInfo = tmp_TargetInfo_;
		tmpTgt.mRadarSignature.mSignatureType = radarSignature::SignatureType::SigByType;
		tmpTgt.isMasking = false;
		mTargetsList.emplace_back(tmpTgt);
	}
	
	return true;
}

std::unordered_map<std::string, std::any>* jammer_model::GetOutput() {
	params_.clear();
	state_ = CSInstanceState::IS_RUNNING;
	params_.emplace("ForceSideID", GetForceSideID());
	params_.emplace("ModelID", GetModelID());
	params_.emplace("InstanceName", GetInstanceName());
	params_.emplace("ID", GetID());
	params_.emplace("State", uint16_t(GetState()));
	//vector<detectResults> resultsMap;
	//for (auto& it : mResults) {
	//		resultsMap.emplace_back(it);
	//}
	//params_.emplace("detected_targets", resultsMap);

	params_.emplace("jammer_power", mJammerPower);


	params_.emplace("EW_EffectInfo",mJammer.mEW_Effect.ToValueMap());


	//to do电子战效果

	inputs_.clear();
	mTargetsList.clear();

	
	return &params_;
}


bool jammer_model::ParseEquipDataXml(string filePath,
	EquipDataParams& parse_data) {
	std::unordered_map<std::string, std::any> performance_parameters_;

	std::ifstream file(filePath);
	if (!file) {
		std::cerr << "Error opening file: " << filePath << std::endl;
		return false;
	}

	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string xmlContent = buffer.str();

	// 创建 RapidXML 文档对象
	rapidxml::xml_document<> doc;

	// 将 XML 内容加载到 RapidXML 文档中
	doc.parse<0>(&xmlContent[0]);

	// 获取 <ModelInfo> 节点
	rapidxml::xml_node<>* root = doc.first_node("ModelInfo");
	if (!root) {
		std::cerr << "Invalid XML structure: Missing <ModelInfo> root element." << std::endl;
		return false;
	}

	// 获取 <Parameters> 节点
	rapidxml::xml_node<>* parametersElement = root->first_node("Parameters");
	if (!parametersElement) {
		std::cerr << "Invalid XML structure: Missing <Parameters> element." << std::endl;
		return false;
	}

	// 遍历所有 <Parameter> 节点
	for (rapidxml::xml_node<>* parameterElement = parametersElement->first_node("Parameter"); parameterElement != nullptr; parameterElement = parameterElement->next_sibling()) {
		const char* name = parameterElement->first_attribute("name")->value();
		const char* value = parameterElement->first_attribute("value")->value();

		if (name && value) {
			// 将 name 和 value 存储到 unordered_map 中
			try {
				// 判断 value 是整数还是浮动类型
				if (std::string(value).find('.') != std::string::npos) {
					// 假设 value 是浮动类型
					performance_parameters_[name] = std::any(std::stod(value));
				}
				else {
					// 假设 value 是整数类型
					performance_parameters_[name] = std::any(std::stoi(value));
				}
			}
			catch (const std::exception& e) {
				std::cerr << "Error parsing value for " << name << ": " << e.what() << std::endl;
			}
		}
	}



	//try
	//{
	//	std::ifstream ifs(file_path);   //获取性能参数配置文件内容
	//	if (!ifs.is_open())
	//		throw "指定路径下的雷达参数配置文件不存在！";
	//	std::string content = std::string(std::istreambuf_iterator<char>(ifs), std::istreambuf_iterator<char>());
	//	rapidxml::xml_document<> doc;
	//	doc.parse<0>((char*)content.data());
	//	auto PlanePerformanceParametersNode = doc.first_node("Parameters");
	//	if (PlanePerformanceParametersNode != nullptr)
	//	{
	//		for (auto it = PlanePerformanceParametersNode->first_node("Parameter"); it != nullptr; it = it->next_sibling())
	//		{
	//			std::string name = it->first_attribute("name")->value();          //获取name字段参数
	//			std::any value = it->first_attribute("value")->value();  //获取value字段
	//			performance_parameters_.emplace(name, value);
	//		}
	//	}
	//	else
	//	{
	//		throw "未找到PlanePerformanceParameters节点";
	//	}
	//}
	//catch (...)
	//{
	//	return false;
	//}

	auto parameter = performance_parameters_.find("frequency");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.frequency = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("scan_mode");
	if (parameter != performance_parameters_.end())
	{
		int modeNum= std::any_cast<int>(parameter->second);
		radar_equip_data_.scan_mode = static_cast<myAntenna::ScanMode>(modeNum);
	}
	parameter = performance_parameters_.find("ebs_mode");
	if (parameter != performance_parameters_.end())
	{
		int modeNum = std::any_cast<int>(parameter->second);
		radar_equip_data_.ebs_mode = static_cast<myAntenna::EBS_Mode>(modeNum);
	}
	parameter = performance_parameters_.find("scan_stabilization");
	if (parameter != performance_parameters_.end())
	{
		int modeNum = std::any_cast<int>(parameter->second);
		radar_equip_data_.scan_stabilization = static_cast<myAntenna::ScanStabilization>(modeNum);
	}
	parameter = performance_parameters_.find("min_range");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.min_rang = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("max_range");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.max_range = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("min_azScan");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.min_azScan = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("max_azScan");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.max_azScan = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("min_elScan");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.min_elScan = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("max_elScan");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.max_elScan = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("ebs_azSteeringLimit");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.ebs_azSteeringLimit = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("ebs_elSteeringLimit");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.ebs_elSteeringLimit = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("ebs_azLossExponent");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.ebs_azLossExponent = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("ebs_elLossExponent");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.ebs_elLossExponent = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("AZSteeringLoss");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.AZSteeringLoss = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("ELSteeringLoss");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.ELSteeringLoss = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("min_altitude");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.min_altitude = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("max_altitude");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.max_altitude = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("gain");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.gain = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("beamwidth");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.beam_width = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("pattern_type");
	if (parameter != performance_parameters_.end())
	{
		int modeNum = std::any_cast<int>(parameter->second);
		radar_equip_data_.pattern_type = static_cast<antennaPattern::mAntennaModel>(modeNum);
	}
	parameter = performance_parameters_.find("threshold");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.threshold = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("pd");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.pd = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("isUseSwerling");
	if (parameter != performance_parameters_.end())
	{
		int boolNum = std::any_cast<int>(parameter->second);
		radar_equip_data_.isUseSwerling = static_cast<bool>(boolNum);
	}
	parameter = performance_parameters_.find("isUseSwerlingTable");
	if (parameter != performance_parameters_.end())
	{
		int boolNum = std::any_cast<int>(parameter->second);
		radar_equip_data_.isUseSwerlingTable = static_cast<bool>(boolNum);
	}
	parameter = performance_parameters_.find("Pfa");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.Pfa = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("NumberOfPulsesIntergrated");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.NumberOfPulsesIntergrated = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("peak_power");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.peek_power = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("DC");
	if (parameter != performance_parameters_.end())
	{
		radar_equip_data_.DC = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("trans_beam_tilt");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.trans_beam_tilt = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("pulse_compression_ration");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.pulse_compression_ration = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("PRI");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.PRI = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("pulse_width");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.pulse_width = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("trans_internal_loss");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.trans_internal_loss= std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("recei_beam_tilt");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.recei_beam_tilt = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("recei_frequency");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.recei_frequency = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("bandwidth");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.bandwidth = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("recei_internal_loss");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.recei_internal_loss = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("noise_power");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.noise_power = std::any_cast<double>(parameter->second);
	}
	parameter = performance_parameters_.find("hits_to_track_m");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.hits_to_establish_track_m = std::any_cast<int>(parameter->second);
	}
	parameter = performance_parameters_.find("hits_to_track_n");
	if (parameter != performance_parameters_.end()) {
		radar_equip_data_.hits_to_establish_track_n = std::any_cast<int>(parameter->second);
	}
	return true;
}

JAMMER_MODEL_EXPORT CSModelObject* CreateModelObject() {
	//XmtrRcvr* m= new XmtrRcvr();
	CSModelObject* model = new jammer_model();
	return model;
}

bool jammer_model::initVictimReceiverParams() {
	//初始化天线
	mJammer.mVictimAntenna.mMinAzScan = radar_equip_data_.min_azScan;
	mJammer.mVictimAntenna.mMaxAzScan = radar_equip_data_.max_azScan;
	mJammer.mVictimAntenna.mMinElScan = radar_equip_data_.min_elScan;
	mJammer.mVictimAntenna.mMaxElScan = radar_equip_data_.max_elScan;
	mJammer.mVictimAntenna.mEBS_AzCosSteeringLimit = radar_equip_data_.ebs_azSteeringLimit;
	mJammer.mVictimAntenna.mEBS_ElCosSteeringLimit = radar_equip_data_.ebs_elSteeringLimit;
	mJammer.mVictimAntenna.mEBS_AzLossExponent = radar_equip_data_.ebs_azLossExponent;
	mJammer.mVictimAntenna.mEBS_ElLossExponent = radar_equip_data_.ebs_elLossExponent;
	mJammer.mVictimAntenna.mScanMode = radar_equip_data_.scan_mode;
	mJammer.mVictimAntenna.mEBS_Mode = radar_equip_data_.ebs_mode;
	mJammer.mVictimAntenna.mScanStabilization = radar_equip_data_.scan_stabilization;
	mJammer.mVictimAntenna.mMinAlt = radar_equip_data_.min_altitude;
	mJammer.mVictimAntenna.mMaxAlt = radar_equip_data_.max_altitude;

	//初始化天线增益图
	mJammer.mVictimAntennaPattern.gain = radar_equip_data_.gain;
	mJammer.mVictimAntennaPattern.beamwidth = radar_equip_data_.beam_width;
	mJammer.mVictimAntennaPattern.mModelType = radar_equip_data_.pattern_type;
	mJammer.mVictimAntennaPattern.frequency = radar_equip_data_.frequency;
	mJammer.mVictimAntennaPattern.mAZSteeringLoss = radar_equip_data_.AZSteeringLoss;
	mJammer.mVictimAntennaPattern.mELSteeringLoss = radar_equip_data_.ELSteeringLoss;
	//初始化受害者雷达接受机
	mJammer.mRecei.mFrequency = radar_equip_data_.recei_frequency;
	mJammer.mRecei.mBandwidth = radar_equip_data_.bandwidth;
	mJammer.mRecei.mBeamTilt = radar_equip_data_.recei_beam_tilt;
	mJammer.mRecei.mInternalLoss = radar_equip_data_.recei_internal_loss;
	mJammer.mRcvrNoisePower = radar_equip_data_.noise_power;
	mJammer.hits_to_establish_track_m = radar_equip_data_.hits_to_establish_track_m;
	mJammer.hits_to_establish_track_n = radar_equip_data_.hits_to_establish_track_n;
	mJammer.mRecei.mAntenna = mJammer.mAntenna;
	mJammer.mRecei.mAntennaPattern = mJammer.mAntennaPattern;
	mJammer.mEM_Interaction.mClutterPower = 3e-26;

	return true;
}


bool jammer_model::initJammerParams() {
	//初始化天线
	mJammer.mAntenna.mMinAzScan = jammer_equip_data_.min_azScan;
	mJammer.mAntenna.mMaxAzScan = jammer_equip_data_.max_azScan;
	mJammer.mAntenna.mMinElScan = jammer_equip_data_.min_elScan;
	mJammer.mAntenna.mMaxElScan = jammer_equip_data_.max_elScan;
	mJammer.mAntenna.mEBS_AzCosSteeringLimit = jammer_equip_data_.ebs_azSteeringLimit;
	mJammer.mAntenna.mEBS_ElCosSteeringLimit = jammer_equip_data_.ebs_elSteeringLimit;
	mJammer.mAntenna.mEBS_AzLossExponent = jammer_equip_data_.ebs_azLossExponent;
	mJammer.mAntenna.mEBS_ElLossExponent = jammer_equip_data_.ebs_elLossExponent;
	mJammer.mAntenna.mScanMode = jammer_equip_data_.scan_mode;
	mJammer.mAntenna.mEBS_Mode = jammer_equip_data_.ebs_mode;
	mJammer.mAntenna.mScanStabilization = jammer_equip_data_.scan_stabilization;
	mJammer.mAntenna.mMinAlt = jammer_equip_data_.min_altitude;
	mJammer.mAntenna.mMaxAlt = jammer_equip_data_.max_altitude;

	//mJammer.mVictimAntenna= mJammer.mAntenna;
	
	//初始化天线增益图
	mJammer.mAntennaPattern.gain = jammer_equip_data_.gain;
	mJammer.mAntennaPattern.beamwidth = jammer_equip_data_.beam_width;
	mJammer.mAntennaPattern.mModelType = jammer_equip_data_.pattern_type;
	mJammer.mAntennaPattern.frequency= jammer_equip_data_.frequency;
	mJammer.mAntennaPattern.mAZSteeringLoss= jammer_equip_data_.AZSteeringLoss;
	mJammer.mAntennaPattern.mELSteeringLoss = jammer_equip_data_.ELSteeringLoss;

	mJammer.mVictimAntennaPattern= mJammer.mAntennaPattern;
	//初始化目标检测器
	mJammer.mDetectionThreshold = jammer_equip_data_.threshold;
	mJammer.mPdRequried = jammer_equip_data_.pd;
	mJammer.isUseSwerlingDetector = jammer_equip_data_.isUseSwerling;
	mJammer.isUseSwerlingTable = jammer_equip_data_.isUseSwerlingTable;
	mJammer.pfa = jammer_equip_data_.Pfa;
	mJammer.mNumOfPulsesIntergrated = jammer_equip_data_.NumberOfPulsesIntergrated;
	//初始化发射机
	mJammer.mTrans.peakP = jammer_equip_data_.peek_power;
	mJammer.mTrans.DC = jammer_equip_data_.DC;
	mJammer.mTrans.mDutyCycle= jammer_equip_data_.DC;
	mJammer.mTrans.mBeamTilt = jammer_equip_data_.trans_beam_tilt;
	mJammer.mTrans.mPulseCompressionRatio = jammer_equip_data_.pulse_compression_ration;
	mJammer.mTrans.mPulseRepetitionIntervals = jammer_equip_data_.PRI;
	mJammer.mTrans.mPulseWidth = jammer_equip_data_.pulse_width;
	mJammer.mTrans.mInternalLoss = jammer_equip_data_.trans_internal_loss;
	mJammer.mTrans.mAntenna=mJammer.mAntenna;
	mJammer.mTrans.mAntennaPattern = mJammer.mAntennaPattern;
	mJammer.mTrans.mFrequency = jammer_equip_data_.frequency;


	////初始化接收机
	//mJammer.mRecei.mFrequency = jammer_equip_data_.recei_frequency;
	//mJammer.mRecei.mBandwidth = jammer_equip_data_.bandwidth;
	//mJammer.mRecei.mBeamTilt = jammer_equip_data_.recei_beam_tilt;
	//mJammer.mRecei.mInternalLoss = jammer_equip_data_.recei_internal_loss;
	//mJammer.mRcvrNoisePower = jammer_equip_data_.noise_power;
	//mJammer.hits_to_establish_track_m = jammer_equip_data_.hits_to_establish_track_m;
	//mJammer.hits_to_establish_track_n = jammer_equip_data_.hits_to_establish_track_n;
	//mJammer.mRecei.mAntenna = mJammer.mAntenna;
	//mJammer.mRecei.mAntennaPattern = mJammer.mAntennaPattern;
	//mJammer.mEM_Interaction.mClutterPower = 3e-26;

	return true;
}

JAMMER_MODEL_EXPORT void DestroyMemory(void* mem, bool is_array) {
	if (is_array) {
		delete[]((jammer_model*)mem);
	}
	else {
		delete ((jammer_model*)mem);
		std::cout << "成功销毁实例" << std::endl;
	}
}
