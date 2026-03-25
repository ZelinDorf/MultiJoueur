#include "pch.h"
#include "Socket.h"
#include "Data.h"

#define MAGIC_NUMBER 0xFF71FE3F

Socket::Socket()
{
    mSock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (mSock == INVALID_SOCKET)
    {
        std::cout << "Erreur creation socket : " << SOCKETS::GetError() << std::endl;
        return;
    }
    else
        std::cout << "Creation du socket" << std::endl;

    

    InitializeCriticalSection(&Profil);
}

Socket::~Socket()
{
    SOCKETS::CloseSocket(mSock);
    DeleteCriticalSection(&Profil);
}

void Socket::InitADDR(PCSTR path, int port)
{
    if (inet_pton(AF_INET, path, &mAddr.sin_addr) <= 0)
    {
        std::cout << "Fail to create addr" << std::endl;
        return;
    }
    mAddr.sin_family = AF_INET;
    mAddr.sin_port = htons(port);
}

char* Socket::RecFrom(const char* buf)
{
    if (!mCanRecv) return 0;

    char data[1024 + 1];

    int received = 0;
    sockaddr_in from;
    int fromlen = sizeof(from);

    received = recvfrom(mSock, data, 1024, 0, (sockaddr*)&from, &fromlen);
    if (received == SOCKET_ERROR) {
        std::cerr << "recv failed: " << WSAGetLastError() << std::endl;
    }
    else
    {
        data[received] = 0;

        CheckData(&from, data);
    }
}

void Socket::SendTo(Data data, std::string to)
{
    EnterCriticalSection(&Profil);
    m_mProfils[to].mMsg.push_back(data);
    LeaveCriticalSection(&Profil);
}

void Socket::SendSecurTo(Data data, std::string to)
{
    EnterCriticalSection(&Profil);
    m_mProfils[to].mSecureMsg.push_back(data);
    LeaveCriticalSection(&Profil);
}

void Socket::Update(float dt)
{
    EnterCriticalSection(&Profil);
    FinalSend();
    FinalSecureSend();
    UpdateWaitingMsg(dt);
    LeaveCriticalSection(&Profil);
}

void Socket::FinalSend()
{
    for (auto& [key, data] : m_mProfils)
    {
        const char* id = key.c_str();
        Send(id, data);
        data.mMsg.clear();
    }

    if (!mCanRecv)
        mCanRecv = true;
}

void Socket::FinalSecureSend()
{
    for (auto& [key, data] : m_mProfils)
    {
        const char* id = key.c_str();
        Send(id, data, true);
        data.mSecureMsg.clear();
    }

    //clear les securmsg

    if (!mCanRecv)
        mCanRecv = true;
}

void Socket::Send(const char* key, ProfilData& data, bool isSecure)
{
    size_t var_len = 0;

    std::vector<Data> msg;

    if (isSecure)
        msg = data.mSecureMsg;
    else
        msg = data.mMsg;

    for (Data tdata : msg)
    {
        var_len += tdata.GetSize();
    }

    if (var_len == 0) return;

    uint32_t magic = MAGIC_NUMBER;

    int sizeHeaders = 4 + 12 + 1 + 1 + 1;

    size_t buf_len = var_len + sizeHeaders;

    std::vector<char*> buffers;

    float nbB = (float)buf_len / 1024.f;

    for (int i = 0; i < nbB; i++)
    {
        char* buf = new char[buf_len];
        buffers.push_back(buf);
    }

    size_t offset = 0;
    char* currentBuf = buffers[0];
    int currentIndex = 0;

    for (char* buff : buffers)
    {
        memcpy(buff + offset, &magic, 4);
    }
    offset += 4;

    //ip
    for (char* buff : buffers)
    {
        memcpy(buff + offset, &*mId, 12);
    }
    offset += 12;

    //id message
    int startId = data.idMsg;
    for (char* buff : buffers)
    {
        int id = data.idMsg;

        data.idMsg++;

        if (data.idMsg == 256)
            data.idMsg = 1;

        memcpy(buff + offset, &id, 1);
    }
    offset++;

    for (char* buff : buffers)
    {
        memcpy(buff + offset, &isSecure, 1);
    }
    offset++;

    for (Data tdata : msg)
    {
        if (offset + tdata.GetSize() >= 1023)
        {
            currentBuf = buffers[currentIndex + 1];
            currentIndex++;
            offset = sizeHeaders - 1;
        }

        memcpy(currentBuf + offset, tdata.GetByte(), tdata.GetSize());
        offset += tdata.GetSize();
    }

    for (char* buf : buffers)
    {
        //add cmd end before send
        int cmd = END;
        memcpy(buf + buf_len - 1, &cmd, 1);

        int send = sendto(mSock, buf, buf_len, 0, (sockaddr*)&m_mProfils[key], sizeof(m_mProfils[key]));
        if (send == SOCKET_ERROR)
            std::cout << "Failed to sent" << std::endl;

        if (isSecure)
        {
            data.m_vWaitingMsg.push_back(WaitingMsg(startId, buf, buf_len));
            startId++;

            if (startId == 256)
                startId = 1;
        }
        else
            delete[] buf;
    }
}

void Socket::UpdateWaitingMsg(float dt)
{
    for (auto& [key, data] : m_mProfils)
    {
        for (WaitingMsg& msg : data.m_vWaitingMsg)
        {
            msg.waitProgress -= dt;
            msg.lifeTime -= dt;

            if (msg.waitProgress <= 0)
            {
                int send = sendto(mSock, msg.msg, msg.size, 0, (sockaddr*)&m_mProfils[key], sizeof(m_mProfils[key]));
                if (send == SOCKET_ERROR)
                    std::cout << "Failed to resend" << std::endl;

                msg.waitProgress = msg.waitTime;
            }

            if (msg.lifeTime <= 0)
            {
                std::cout << "Failed to send/receive an importante message : Lost of connexion" << std::endl;
            }
        }
    }
}

void Socket::CheckData(sockaddr_in* from, char data[1024 + 1])
{
    int offset = 0;

    //Check magic number
    char magic_number[4];

    memcpy(magic_number, data, 4);

    char test[4];
    uint32_t magic = MAGIC_NUMBER;
    memcpy(test, &magic, 4);
    offset += 4;

    if (*magic_number != *test) return;

    //check id of from
    char id[13];
    memcpy(&id, data + offset, 12);
    id[12] = 0;
    offset += 12;

    //check idMsg
    int idMsg = 0;
    memcpy(&idMsg, data + offset, 1);
    offset++;

    bool isSecure = false;
    memcpy(&isSecure, data + offset, 1);
    offset++;

    if (isSecure)
    {
        std::cout << "Receive secure msg" << std::endl;

        //Send confirmation
        Data d;
        d.Init(Cmd::RECEIVE, { &idMsg }, { Type::TYPE_INT1 });

        SendTo(d, id);
    }
    EnterCriticalSection(&Profil);
    int diff = idMsg - m_mProfils[id].lastIdMsg;
    m_mProfils[id].lastIdMsg = idMsg;
    LeaveCriticalSection(&Profil);

    if (diff >= 0 && diff < 128)
        ReadCMD(id, data, from);
    //else
        //std::cout << std::endl; //debug
}

void Socket::CreateProfils(char* id, sockaddr_in addr)
{
    EnterCriticalSection(&Profil);
    m_mProfils[id].ip = addr;
    LeaveCriticalSection(&Profil);
}

void Socket::DeleteProfils(char* id)
{
    EnterCriticalSection(&Profil);
    m_mProfils.erase(id);
    LeaveCriticalSection(&Profil);
}

void Socket::LinkCmdFunc(Cmd cmd, std::function<void(const char*, char*, sockaddr_in*)> function)
{
    m_mFunction[cmd] = function;
}

void Socket::ReadCMD(char* id, char data[1024 + 1], sockaddr_in* from)
{
    int offset = 18;

    int cmd = 0;

    memcpy(&cmd, data + offset, 1);
    offset++;

    while (cmd < Cmd::END) //to avoid crash if problem with offset
    {
        switch (cmd)
        {
        case Cmd::CONNECT:
        {
            char cid[1];

            memcpy(&cid, data + offset, 1);
            offset++;

            m_mFunction[CONNECT](cid, id, from); //pas que la data associer

            break;
        }
        case Cmd::DISCONNECT:
        {

            m_mFunction[DISCONNECT](nullptr, id, from);

            break;
        }
        case Cmd::DISCONNECTOTHER:
            char idOther[1];
            memcpy(&idOther, data + offset, 1);
            offset++;

            m_mFunction[DISCONNECTOTHER](idOther, id, from);
            break;
        case Cmd::POS_PLAYER:
        {
            char pos[12];

            memcpy(&pos, data + offset, 12);

            m_mFunction[POS_PLAYER](pos, id, from);
            offset += 12;
            break;
        }
        case Cmd::RECEIVE:
        {
            std::cout << "Receive confirmation on reception" << std::endl;

            char idMsg[1];
            memcpy(&idMsg, data + offset, 1);
            offset++;

            ReceptionConfirmation(idMsg, id);
            
            break;
        }
        case Cmd::CREATE:
        {
            char pos[25];

            memcpy(&pos, data + offset, 25);
            offset += 25;

            m_mFunction[CREATE](pos, id, from);

            break;
        }
        case Cmd::CREATEOTHER:
        {
            char other[25];

            memcpy(&other, data + offset, 25);
            offset += 25;

            m_mFunction[CREATEOTHER](other, id, from);

            break;
        }
        case Cmd::POSOTHER:
        {
            char other[13];

            memcpy(&other, data + offset, 13);
            offset += 13;

            m_mFunction[POSOTHER](other, id, from);

            break;
        }
        case Cmd::ALLROTATION:
        {
            char rot[72];

            memcpy(&rot, data + offset, 72);
            offset += 72;

            m_mFunction[ALLROTATION](rot, id, from);

            break;
        }
        case Cmd::ALLROTATIONOTHER:
        {
            char rot[61];

            memcpy(&rot, data + offset, 61);
            offset += 61;

            m_mFunction[ALLROTATIONOTHER](rot, id, from);

            break;
        }
        case Cmd::CREATEMISSILE:
        {
            m_mFunction[CREATEMISSILE](nullptr, id, from);

            break;
        }
        case Cmd::CREATEOTHERMISSILE:
        {
            char other[2];

            memcpy(&other, data + offset, 2);
            offset += 2;

            m_mFunction[CREATEOTHERMISSILE](other, id, from);

            break;
        case Cmd::ALREADYCONNECTED:

            m_mFunction[ALREADYCONNECTED](nullptr, id, from);

            break;
        case Cmd::SENDDATA:
            char info[29];

            memcpy(&info, data + offset, 29);
            offset += 29;

            m_mFunction[SENDDATA](info, id, from);
            break;
        }
        case Cmd::TOOKDAMAGE:
        {
            char dmg[4];

            memcpy(&dmg, data + offset, 4);
            offset += 4;

            m_mFunction[TOOKDAMAGE](dmg, id, from);

            break;
        }
        case Cmd::DESTROYMISSILE:
        {
            char idMissile[1];

            memcpy(&idMissile, data + offset, 1);
            offset++;

            m_mFunction[DESTROYMISSILE](idMissile, id, from);

            break;
        }
        case Cmd::ISDEAD:
        {
            m_mFunction[ISDEAD](nullptr, id, from);

            break;
        }
        case Cmd::OTHERPLAYERDEAD:
        {
            char respawn[1];

            memcpy(&respawn, data + offset, 1);
            offset++;

            m_mFunction[OTHERPLAYERDEAD](respawn, id, from);

            break;
        }
        case Cmd::RESPAWN:
        {
            m_mFunction[RESPAWN](nullptr, id, from);
            break;
        }
        case Cmd::PING:
            m_mFunction[PING](nullptr, id, from);
            break;
        case Cmd::RESPAWNOTHER:
        {
            char spawn[13];

            memcpy(&spawn, data + offset, 13);
            offset += 13;

            m_mFunction[RESPAWNOTHER](spawn, id, from);

            break;
        }
        case Cmd::GETPOINT:
            m_mFunction[GETPOINT](nullptr, id, from);
            break;
        default:
        {
            break;
        }
        }

        memcpy(&cmd, data + offset, 1);
        offset++;
    }
}

void Socket::ConnectPlayer(sockaddr_in* from, char data[1])
{
    int id = 0;

    memcpy(&id, data, 1);
}

void Socket::ExtractPosPlayer(char data[12])
{
}

void Socket::ReceptionConfirmation(const char* data, char* id)
{
    int idMsg = 0;
    memcpy(&idMsg, data, 1);

    int i = 0;
    EnterCriticalSection(&Profil);
    for (const WaitingMsg& msg : m_mProfils[id].m_vWaitingMsg)
    {
        if (msg.id == idMsg)
        {
            m_mProfils[id].m_vWaitingMsg.erase(m_mProfils[id].m_vWaitingMsg.begin() + i);
            LeaveCriticalSection(&Profil);
            return;
        }

        i++;
    }
    LeaveCriticalSection(&Profil);
}
