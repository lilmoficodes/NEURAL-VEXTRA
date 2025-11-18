#pragma once
#include "../src/config.h"
#include <thread>
#include <string>
#include <chrono>
class ErrorToast
{
public:
	 void ShowGLFWToast(const std::string& message, unsigned const int width=400, unsigned const int height=90, int durationMs=5000);
};

