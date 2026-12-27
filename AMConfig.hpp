#pragma once
#include <SimpleIni.h>
#include "message_box.hpp"

/*
	AMUpdater General Setting
*/

CSimpleIniA AMConfig;

void AMConfigDebugStringA(std::string str) {
	std::cout << "[ INI ] " + str << std::endl;
}

void AMConfig_Init() {
	SI_Error rc = AMConfig.LoadFile("./AMConfig.ini");
	if (rc < 0) { 
		ErrorMessageBoxAndExit("Load AMConfig Failed");
	};
}

std::string AMConfig_GetRevision() {

	const char* game_rev = AMConfig.GetValue("AMUpdaterConfig", "amucfg-game_rev", "0");
	const char* game_ver = AMConfig.GetValue("MuchaCAConfig", "cacfg-game_ver", "00.00");

	std::string rev = game_rev;
	std::string ver = game_ver;

#ifdef _DEBUG
	AMConfigDebugStringA(rev + "." + ver);
#endif // _DEBUG


	return rev + "." + ver;
}

std::string AMConfig_GetServer() {

	// amucfg-update_url lets the updater use its own server without touching the Mucha URL
	const char* auth_server_url = AMConfig.GetValue("AMUpdaterConfig", "amucfg-update_url",
		AMConfig.GetValue("MuchaCAConfig", "cacfg-auth_server_url", "error"));

#ifdef _DEBUG
	AMConfigDebugStringA(auth_server_url);
#endif // _DEBUG

	return auth_server_url;
}

int AMConfig_GetCountdown() {

	const char* countdown_time = AMConfig.GetValue("AMUpdaterConfig", "amucfg-countdown", "5");

#ifdef _DEBUG
	AMConfigDebugStringA(countdown_time);
#endif // _DEBUG

	return std::stoi(countdown_time);
}

// Titles saved as Shift-JIS are converted to UTF-8, which SDL_ttf expects.
std::string AMConfig_ToUtf8(const std::string& text) {
	// Already valid UTF-8 (including plain ASCII): keep as is
	if (text.empty() || MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.c_str(), -1, nullptr, 0) > 0)
		return text;

	int wideLen = MultiByteToWideChar(932, 0, text.c_str(), -1, nullptr, 0);
	if (wideLen <= 0) return text;
	std::wstring wide(wideLen, L'\0');
	MultiByteToWideChar(932, 0, text.c_str(), -1, wide.data(), wideLen);

	int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
	if (utf8Len <= 0) return text;
	std::string utf8(utf8Len, '\0');
	WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, utf8.data(), utf8Len, nullptr, nullptr);
	utf8.resize(utf8Len - 1); // drop the terminating null
	return utf8;
}

std::string AMConfig_GetGameTitle() {

	const char* title = AMConfig.GetValue("AMUpdaterConfig", "amucfg-title", "NO GAME");

#ifdef _DEBUG
	AMConfigDebugStringA(title);
#endif // _DEBUG

	return AMConfig_ToUtf8(title);
}

std::string AMConfig_GetGameCD() {

	const char* game_cd = AMConfig.GetValue("MuchaCAConfig", "cacfg-game_cd", "");

#ifdef _DEBUG
	AMConfigDebugStringA(game_cd);
#endif // _DEBUG

	return game_cd;
}

std::string AMConfig_GetDlImagePath() {

	const char* downloadPath = AMConfig.GetValue("MuchaDtConfig", "dtcfg-dl_image_path", "./");

	std::string result = downloadPath;

	for (auto& c : result) {
		if (c == '\\') c = '/';
	}

#ifdef _DEBUG
	AMConfigDebugStringA(result);
#endif // _DEBUG

	return result;
}

std::string AMConfig_GetNetId() {

	CSimpleIniA WritableConfig;
	const char* writableConfig = AMConfig.GetValue("AMAuthdConfig", "amdcfg-writableConfig", "error");

	std::string wconfigPath = writableConfig;
	SI_Error rc = WritableConfig.LoadFile(wconfigPath.c_str());
	if (rc < 0) {
		ErrorMessageBoxAndExit("Load WritableConfig Failed");
	}

	const char* netId = WritableConfig.GetValue("RuntimeConfig", "netID", "");

#ifdef _DEBUG
	AMConfigDebugStringA(netId);
#endif // _DEBUG

	return netId;
}

// im not sure this stuff will working or not
std::string AMConfig_GetSerial() {
	CSimpleIniA WritableConfig;
	const char* writableConfig = AMConfig.GetValue("AMAuthdConfig", "amdcfg-writableConfig", "error");

	std::string wconfigPath = writableConfig;
	SI_Error rc = WritableConfig.LoadFile(wconfigPath.c_str());
	if (rc < 0) {
		ErrorMessageBoxAndExit("Load WritableConfig Failed");
	}

	const char* serial = WritableConfig.GetValue("RuntimeConfig", "serialID", "");

#ifdef _DEBUG
	AMConfigDebugStringA(serial);
#endif // _DEBUG

	return serial;
}

void AMConfig_WriteRevision(std::string targetRev) {

	// 0 1 2 3 4 5 6 7
	//   X . X X . X X
	std::string game_rev = targetRev.substr(0, 1);
	std::string game_ver = targetRev.substr(2, targetRev.size() - 1);

	SI_Error rc1 = AMConfig.SetValue("AMUpdaterConfig", "amucfg-game_rev", game_rev.c_str());
	if (rc1 < 0)
		AMConfigDebugStringA("Warning: Cannot update Revision 1");

	SI_Error rc2 = AMConfig.SetValue("MuchaCAConfig", "cacfg-game_ver", game_ver.c_str());
	if (rc2 < 0)
		AMConfigDebugStringA("Warning: Cannot update Revision 2");

	SI_Error rc3 = AMConfig.SaveFile("AMConfig.ini");
	if (rc3 < 0)
		AMConfigDebugStringA("Warning: Cannot save file");

	return;
}