#pragma once
#include <Windows.h>
#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <string>
#include <comdef.h>
#include <Wbemidl.h>
#pragma comment(lib, "wbemuuid.lib")


class tslog
{
public:
	void log(const std::string& status, const std::string& speech);
	void safeExit(bool continues);
}; inline tslog* _tslog;

class ts
{
public:
	inline std::string getMotherboardVendor();
}; inline ts* _ts;