#pragma once

#ifdef _DEBUG
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-core-debug.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-render-debug.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-engine-debug.lib")
#else
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-core.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-render.lib")
	#pragma comment(lib, "../../lib/cpulib/lib/cpu-engine.lib")
#endif

#include "../../lib/cpulib/include/cpu-engine/cpu-engine.h"
#include "../Lib/Data.h"
#include "../Lib/SOCKETS.h"
#include "../Lib/Socket.h"
#include "../Lib/Utils.h"
#include "../Lib/Tank.h"
#include "../Lib/InputText.h"

#define ROMAIN_IP "10.10.137.12"
#define ILAN_IP "10.10.137.14"
#define JUKLIE_IP "10.10.137.61"
#define OUR_PC "127.0.0.1"
#define SERVER_PC "10.10.137.20"

#define ROMAIN_MAC "6C02E051E5EB"
#define PERSO_ROMAIN "246A0EC8EDB2"

#define DEBUG_STOP std::cout << std::endl;

#define WIN_WIDTH 1600
#define WIN_HEIGHT 900