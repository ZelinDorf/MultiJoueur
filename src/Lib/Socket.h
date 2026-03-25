#pragma once
#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#include "SOCKETS.h"

#include <functional>

enum Cmd {
    NONE,
    RECEIVE,
    CONNECT,
    ALREADYCONNECTED,
    SENDDATA,
    DISCONNECT, //uptade de la map PlayerData
    DISCONNECTOTHER,
    POS_PLAYER,
    POSOTHER,
    CREATE,
    CREATEOTHER,
    ALLROTATION,
    ALLROTATIONOTHER,
    CREATEMISSILE,
    CREATEOTHERMISSILE,
    DESTROYMISSILE,
    TOOKDAMAGE,
    ISDEAD,
    OTHERPLAYERDEAD,
    RESPAWN,
    RESPAWNOTHER,
    PING,
    GETPOINT,
    END
};

struct WaitingMsg 
{
    int id = 0;
    char* msg = nullptr;
    int size = 0;
    float waitTime = 10;
    float waitProgress = 10;
    float lifeTime = 60;
};

class Data;

class ProfilData
{
public:
    sockaddr_in ip;
    std::vector<Data> mMsg;
    std::vector<Data> mSecureMsg;
    std::vector<WaitingMsg> m_vWaitingMsg;
    int idMsg = 1; // 0 < idMsg < 256
    int lastIdMsg = 0;
};

class Socket
{
private:
    std::map<std::string, ProfilData> m_mProfils;

    std::map<Cmd, std::function<void(const char*, char*, sockaddr_in*)>> m_mFunction;

    CRITICAL_SECTION Profil;

protected:
    char* mId;

    bool mCanRecv = false;

public:
    SOCKET mSock;
    sockaddr_in mAddr;

    Socket();

    ~Socket();

    virtual void InitADDR(PCSTR path, int port);
    void SetId(char* id) { mId = id; }
    char* GetId() { return mId; }

    char* RecFrom(const char* buf = "");
    void SendTo(Data data, std::string to);
    void SendSecurTo(Data data, std::string to);
    void FinalSecureSend();
    void Update(float dt);

    void CheckData(sockaddr_in* from, char data[1024+1]);

    void CreateProfils(char* id, sockaddr_in addr);
    void DeleteProfils(char* id);

    void LinkCmdFunc(Cmd cmd, std::function<void(const char*, char*, sockaddr_in*)> function);

private:
    void ReadCMD(char* id, char data[1024 + 1], sockaddr_in* from);

    void ConnectPlayer(sockaddr_in* from, char data[1]);
    void ExtractPosPlayer(char data[12]);
    void ReceptionConfirmation(const char* data, char* id);

    void FinalSend();
    void Send(const char* id, ProfilData& data, bool isSecure = false);
    void UpdateWaitingMsg(float dt);
};
