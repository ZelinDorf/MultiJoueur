#include "pch.h"
#include "main.h"
#include "../Lib/Consol.h"

#ifdef _DEBUG
int WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
{
	Consol::InitConsol();
	CPU_RUN(WIN_WIDTH, WIN_HEIGHT, false, true);
	Consol::DeleteConsol();
	return 0;
}
#else
int WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
{
	CPU_RUN(WIN_WIDTH, WIN_HEIGHT, false, true);
	return 0;
}

#endif // !_DEBUG