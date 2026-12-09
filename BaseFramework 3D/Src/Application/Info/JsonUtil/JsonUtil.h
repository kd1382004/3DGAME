#pragma once

class JsonUtil
{
public:

	static bool LoadJson(const std::string& _filePath, nlohmann::json& _outData);

	static bool SaveJson(const std::string& _filePath, const nlohmann::json& _data, int _indent = 0);

private:

};
