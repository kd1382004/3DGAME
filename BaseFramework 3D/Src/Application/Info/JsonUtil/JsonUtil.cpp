#include "JsonUtil.h"		//JSONの読み書き

bool JsonUtil::LoadJson(const std::string& _filePath, nlohmann::json& _outData)
{
	std::ifstream file(_filePath);
	if (!file.is_open())
	{
		return false;
	}
	nlohmann::json outData = nlohmann::json::parse(file, nullptr, false);
	if (outData.is_discarded())
	{
		return false;
	}
	_outData = outData;

	return true;
}

bool JsonUtil::SaveJson(const std::string& _filePath, const nlohmann::json& _data, int _indent)
{
	std::ofstream file(_filePath);
	if (!file.is_open())
	{
		return false;
	}

	file << std::setw(_indent) << _data;
	file.close();

	return true;
}
