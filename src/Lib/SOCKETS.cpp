#include "pch.h"
#include "SOCKETS.h"

void SOCKETS::Start()
{
    WSADATA data;
    WSAStartup(MAKEWORD(2, 2), &data);
}

void SOCKETS::Release()
{
    WSACleanup();
}

int SOCKETS::GetError()
{
    return WSAGetLastError();
}

void SOCKETS::CloseSocket(SOCKET socket)
{
    closesocket(socket);
}
