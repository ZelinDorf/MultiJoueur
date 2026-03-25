#pragma once
#include <Windows.h>
#include <iostream>

class Consol
{
public:
	static void InitConsol() {
        // Crée une console attachée à l'application
        AllocConsole();

        // Redirige les flux standard vers la console
        FILE* f;
        freopen_s(&f, "CONOUT$", "w", stdout); // pour std::cout
        freopen_s(&f, "CONOUT$", "w", stderr); // pour std::cerr
        freopen_s(&f, "CONIN$", "r", stdin);   // pour std::cin
	};

    static void DeleteConsol() {
        FreeConsole();
    };
};

