#pragma once
#include "../src/config.h"
#include <stdexcept>
#include <fstream>
#include <filesystem>
class FileUtils
{
public : 
	static std::vector<char> readFile(const std::string& filename);
};

