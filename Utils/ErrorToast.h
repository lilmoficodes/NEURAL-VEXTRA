#pragma once
#include "../src/config.h"
#include <thread>
#include <string>
#include <chrono>
class ErrorToast
{
public:
	 void ShowGLFWToast(unsigned const int width, unsigned const int height, const std::string &message, int durationMs=5000);
};

