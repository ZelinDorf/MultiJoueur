#include "pch.h"
#include <stdio.h>
#include <Windows.h>
#include <initguid.h>
#include <iphlpapi.h>
#include <iomanip>
#pragma comment(lib, "iphlpapi.lib")


using namespace Utils;

App::App()
{
	s_pApp = this;
	CPU_CALLBACK_START(OnStart);
	CPU_CALLBACK_UPDATE(OnUpdate);
	CPU_CALLBACK_EXIT(OnExit);
	CPU_CALLBACK_RENDER(OnRender);
}

App::~App()
{
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

DWORD WINAPI GetMSG(LPVOID lpParam)
{
	Socket* sock = (Socket*)lpParam;

	while (true)
	{
		sock->RecFrom();
	}

	return 1;
}

void App::OnStart()
{
	// YOUR CODE HERE
	InitializeCriticalSection(&SecureTank);

	SOCKETS::Start();

	m_pSock = new Socket;

	//////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////
	char* pMac = GetMac();

	char* mac = new char[13];
	int index = 0;
	for (int i = 0; i < 18; i++)
	{
		if (pMac[i] != ':')
		{
			mac[index] = pMac[i];
			index++;
		}
	}
	free(pMac);
	std::cout << mac << std::endl;

	m_pSock->SetId(mac);

	//////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////

	//input test
	{
		mTextInput.SetActive(true);

		mTextInput.Create(30);

		int32_t width = WIN_WIDTH * 0.5;
		int32_t height = WIN_HEIGHT * 0.4;

		mTextInput.SetPos({width, height});
		mTextInput.SetAnchor(CPU_TEXT_CENTER);

		mTextInput.SetText("Entrez l'IP du serveur : \n");
	}

	m_pSock->SetId(mac);

	m_pSock->LinkCmdFunc(CREATE, [this](const char* data, char* id, sockaddr_in* from) {this->Create(data); });
	m_pSock->LinkCmdFunc(CREATEOTHER, [this](const char* data, char* id, sockaddr_in* from) {this->CreateOther(data); });
	m_pSock->LinkCmdFunc(POSOTHER, [this](const char* data, char* id, sockaddr_in* from) {this->UpdatePosOther(data, id); });
	m_pSock->LinkCmdFunc(ALLROTATIONOTHER, [this](const char* data, char* id, sockaddr_in* from) {this->AllRotationOther(data); });
	m_pSock->LinkCmdFunc(DISCONNECT, [this](const char* data, char* id, sockaddr_in* from) {this->Disconnect(); });
	m_pSock->LinkCmdFunc(CREATEOTHERMISSILE, [this](const char* data, char* id, sockaddr_in* from) {this->CreateOtherMissile(data); });
	m_pSock->LinkCmdFunc(DISCONNECTOTHER, [this](const char* data, char* id, sockaddr_in* from) {this->DisconnectOther(data); });
	m_pSock->LinkCmdFunc(ALREADYCONNECTED, [this](const char* data, char* id, sockaddr_in* from) {this->RetryConnexion(); });
	m_pSock->LinkCmdFunc(SENDDATA, [this](const char* data, char* id, sockaddr_in* from) {this->GetStartStat(data); });
	m_pSock->LinkCmdFunc(TOOKDAMAGE, [this](const char* data, char* id, sockaddr_in* from) {this->TankDamage(data); });
	m_pSock->LinkCmdFunc(OTHERPLAYERDEAD, [this](const char* data, char* id, sockaddr_in* from) {this->Dead(data); });
	m_pSock->LinkCmdFunc(RESPAWNOTHER, [this](const char* data, char* id, sockaddr_in* from) {this->RespawnOthers(data); });
	m_pSock->LinkCmdFunc(DESTROYMISSILE, [this](const char* data, char* id, sockaddr_in* from) {this->DestroyMissile(data); });
	m_pSock->LinkCmdFunc(PING, [this](const char* data, char* id, sockaddr_in* from) {this->Ping(); });
	m_pSock->LinkCmdFunc(GETPOINT, [this](const char* data, char* id, sockaddr_in* from) {this->GetPoint(); });

	mMeshMissile.CreateSphere(0.5f, 12, 12, cpu::ToColor(0, 0, 0));

	// Map
	mMeshMap.CreatePlane(mSize, mSize, mColorMap);
	mMaterialMap.color = mColorMap;

	int width = 20;
	int length = 20;

	for (int i = -width; i < width; i ++)
	{
		for (int j = -length; j < length; j ++)
		{
			cpu_entity* floor = cpuEngine.CreateEntity();
			floor->pMesh = &mMeshMap;
			floor->transform.pos = { mSize + (mSize * i), 0.f, mSize + (mSize * j) };
			floor->transform.AddYPR(0.f, XM_PI / 2);

			if ( (i + j) % 2 == 0)
				floor->pMaterial = &mMaterialMap;
			else
				floor->pMaterial = &mMaterialMap2;
		}
	}

	cpuEngine.GetCamera()->far = 1000; //a revoir
	cpuEngine.GetCamera()->UpdateProjection();

	mFont.Create(20);
	
}

void App::Connection()
{
	if (mTextInput.IsFinished() && mId != -1)
	{
		mIsConnected = true;
		return;
	}

	mTextInput.HandleInput();

	if (mTextInput.IsFinished() && mId == -1 && mIP == nullptr)
	{
		std::string temp = mTextInput.GetText();

		mIP = temp.c_str();		
		
		m_pSock->InitADDR(mIP, 1888);
		m_pSock->CreateProfils((char*)ROMAIN_MAC, m_pSock->mAddr);

		mTextInput.Reset();

		mTextInput.SetText("Choisissez votre ID : \n");
	}


	if(mTextInput.IsFinished() && mIP != nullptr)
	{
		std::string temp = mTextInput.GetText();
		   
		mId = atoi(temp.c_str());

		mTextInput.SetActive(false);

		Data data;
		data.Init(Cmd::CONNECT, { &mId }, { TYPE_INT1 });

		m_pSock->SendSecurTo(data, (char*)ROMAIN_MAC);


		HANDLE thread = CreateThread(NULL, NULL, GetMSG, m_pSock, NULL, NULL);
	}
}

void App::OnUpdate()
{
	// YOUR CODE HERE
	float dt = cpuTime.delta;

	EnterCriticalSection(&SecureTank);
	if (!mIsConnected)
	{
		Connection();
	}
	else if (m_pTank != nullptr)
	{
		mShootProgress -= dt;
		mPingServeurProgress -= dt;

		std::cout << mPingServeurProgress << std::endl;

		if (mPingServeurProgress <= 0)
		{
			std::cout << "Lost of connection with serveur, restart the app" << std::endl;
			LeaveCriticalSection(&SecureTank);
			return;
		}

		Data ping;
		ping.Init(PING);

		m_pSock->SendTo(ping, (char*)ROMAIN_MAC);
		//////////////
		if (!m_pTank->IsDead())
		{
			m_pTank->UpdateTank();

			Data data;
			data.Init(POS_PLAYER, { m_pTank->GetPos() }, { TYPE_XMFLOAT3 });

			m_pSock->SendTo(data, (char*)ROMAIN_MAC);

			XMFLOAT4 quatW = m_pTank->GetRotationWheel();
			XMFLOAT4 quatT = m_pTank->GetRotationTurret();
			XMFLOAT4 quatC = m_pTank->GetRotationCanon();

			XMFLOAT3 posC = m_pTank->GetCanon()->transform.pos;
			XMFLOAT3 posF = m_pTank->GetFirePos();

			Data rot;
			rot.Init(ALLROTATION, { &quatW,&quatT,&quatC,&posC,&posF }, { TYPE_XMFLOAT4, TYPE_XMFLOAT4, TYPE_XMFLOAT4, TYPE_XMFLOAT3, TYPE_XMFLOAT3 });

			m_pSock->SendTo(rot, (char*)ROMAIN_MAC);

			if (cpuInput.IsKeyDown(VK_SPACE))
			{
				Shooting(dt);
			}
		}
		else
		{
			mRespawnProgress -= dt;
			Respawn(dt);
		}
	}

	m_pSock->Update(dt);
	LeaveCriticalSection(&SecureTank);
}

void App::OnExit()
{
	Disconnect();
	// YOUR CODE HERE
	SOCKETS::Release();
	DeleteCriticalSection(&SecureTank);
}

void App::OnRender(int pass)
{
	if(mTextInput.IsActive())
		mTextInput.Render();

	cpu_camera* camera = cpuEngine.GetCamera();
	int width = cpuEngine.GetWindow()->GetWidth();
	int height = cpuEngine.GetWindow()->GetHeight();

	// "||||||||||||||||||||||||||||||||||||||||||||||||||"

	if (m_pTank != nullptr)
	{
		std::string life;

		XMFLOAT3 colorLife;

		for (int i = 0; i < m_pTank->GetLife(); i++)
		{
			if (life.size() <= 25 && life.size() >= 11)
			{
				colorLife = CPU_ORANGE;
			}
			else if (life.size() <= 10)
			{
				colorLife = CPU_RED;
			}
			else
			{
				colorLife = CPU_GREEN;
			}
			life.push_back('I'); 
		}

		cpuDevice.DrawText(&mFont, life.c_str(), 5.f, 5.f, CPU_TEXT_LEFT, &colorLife);

		std::string score = std::to_string(mScore);

		cpuDevice.DrawText(&mFont, score.c_str(), 1550.f, 5.f, CPU_TEXT_RIGHT);
	}

	for (auto [key, player] : m_mPlayers)
	{
		if (player == nullptr) continue;
		if (!player->IsVisible()) continue;

		EnterCriticalSection(&SecureTank);
		if (player != m_pTank)
		{
			XMFLOAT3 pos = (*player->GetPos()) + XMFLOAT3(0.f, 4.f, 0.f);
			XMFLOAT2 screenPos;

			if (Convert::WorldToScreenPos(pos, camera->matView, camera->matProj, width, height, screenPos))
			{
				std::string info = CPU_STR(key);

				cpuDevice.DrawText(&mFont, info.c_str(), screenPos.x, screenPos.y, CPU_TEXT_CENTER);
			}
		}
		LeaveCriticalSection(&SecureTank);
	}

}

void App::MyPixelShader(cpu_ps_io& io)
{
	io.color = io.p.color;
}


void App::Shooting(float dt)
{
	if (mShootProgress <= 0.0f)
	{
		mShootProgress = mShootTime;

		XMFLOAT3 pos = m_pTank->GetFirePos();

		XMFLOAT3 dirShoot = m_pTank->GetCanon()->transform.dir;

		Data missile;
		missile.Init(CREATEMISSILE, {}, {});

		m_pSock->SendTo(missile, (char*)ROMAIN_MAC);
	}
}

void App::Respawn(float dt)
{
	if (mRespawnProgress <= 0.0f)
	{
		Data respawn;
		respawn.Init(RESPAWN);

		m_pSock->SendSecurTo(respawn, (char*)ROMAIN_MAC);
	}
}

void App::Create(const char* data)
{
	XMFLOAT3 pos = { 0.f, 0.f, 0.f };

	memcpy(&pos, data, 12);

	int life = 0;

	memcpy(&life, data + 12, 1);

	XMFLOAT3 color = { 0.f, 0.f, 0.f };

	memcpy(&color, data + 13, 12);

	EnterCriticalSection(&SecureTank);
	m_pTank = new Tank;
	m_pTank->CreateTank(pos, &mMeshMissile, color);
	m_pTank->SetLife(life);
	LeaveCriticalSection(&SecureTank);

	cpuEngine.GetCamera()->transform.SetPosition(0.f + pos.x, 10.f + pos.y, -13.f + pos.z);
}

void App::CreateOther(const char* data)
{
	int id = 0;

	memcpy(&id, data, 1);

	XMFLOAT3 pos = { 0.f, 0.f, 0.f };

	memcpy(&pos, data + 1, 12);

	XMFLOAT3 color = { 0.f, 0.f, 0.f };

	memcpy(&color, data + 13, 12);

	Tank* tank = new Tank;
	tank->CreateTank(pos, &mMeshMissile, color);

	m_mPlayers[id] = tank;
}

void App::UpdatePosOther(const char* data, char* ip)
{
	int id = 0;

	memcpy(&id, data, 1);

	XMFLOAT3 pos = { 0.f, 0.f, 0.f };

	memcpy(&pos, data + 1, 12);

	if (m_mPlayers[id] != nullptr)
	{
		XMFLOAT3 depl = pos - *m_mPlayers[id]->GetPos();

		m_mPlayers[id]->AddPos(depl);
	}
}

void App::AllRotationOther(const char* data)
{
	int offset = 0;

	int id = 0;

	memcpy(&id, data, 1);
	offset++;

	XMFLOAT4 quatW = { 0.f, 0.f, 0.f, 0.f };
	XMFLOAT4 quatT = { 0.f, 0.f, 0.f, 0.f };
	XMFLOAT4 quatC = { 0.f, 0.f, 0.f, 0.f };

	XMFLOAT3 posC = { 0.f, 0.f, 0.f };

	memcpy(&quatW, data + offset, 16);
	offset += 16;
	memcpy(&quatT, data + offset, 16);
	offset += 16;
	memcpy(&quatC, data + offset, 16);
	offset += 16;
	memcpy(&posC, data + offset, 12);
	offset += 12;

	if (m_mPlayers[id] != nullptr)
	{
		m_mPlayers[id]->GetWheel()->transform.quat = quatW;
		m_mPlayers[id]->GetWheel()->transform.SetRotationFromQuaternion();

		m_mPlayers[id]->GetTurret()->transform.quat = quatT;
		m_mPlayers[id]->GetTurret()->transform.SetRotationFromQuaternion();

		m_mPlayers[id]->GetCanon()->transform.quat = quatC;
		m_mPlayers[id]->GetCanon()->transform.SetRotationFromQuaternion();
		m_mPlayers[id]->GetCanon()->transform.pos = posC;
	}
}

void App::DisconnectOther(const char* data)
{
	int idOther = 0;
	memcpy(&idOther, data, 1);

	m_mPlayers[idOther]->DestroyTank();

	m_mPlayers.erase(idOther);
}

void App::RetryConnexion()
{
	mIsConnected = false;
	mTextInput.Reset();
	mTextInput.SetText("Entrez l'IP du serveur : \n");
	mTextInput.SetActive(true);
	mId = -1;
	mIP = nullptr;
}

void App::GetStartStat(const char* data)
{
	Create(data);

	int score = 0;

	memcpy(&score, data + 25, 4);

	mScore = score;

	std::cout << "Restart with old account" << std::endl;
}

void App::SetNewId(const char* data)//to finish
{

}

void App::Disconnect()
{
	Data dscnnct;

	EnterCriticalSection(&SecureTank);
	XMFLOAT3 pos = *m_pTank->GetPos();
	float life = m_pTank->GetLife();
	XMFLOAT3 color = m_pTank->GetColor();
	LeaveCriticalSection(&SecureTank);

	dscnnct.Init(DISCONNECT);

	m_pSock->SendSecurTo(dscnnct, (char*)ROMAIN_MAC);
	m_pSock->FinalSecureSend();
}

void App::Ping()
{
	mPingServeurProgress = mPingServeurTime;
}

char* App::GetMac()
{
	IP_ADAPTER_INFO adapterInfo[16];
	DWORD bufferSize = sizeof(adapterInfo);

	if (GetAdaptersInfo(adapterInfo, &bufferSize) != ERROR_SUCCESS)
	{
		std::cerr << "Erreur GetAdaptersInfo\n";
		return nullptr;
	}

	PIP_ADAPTER_INFO adapter = adapterInfo;

	while (adapter)
	{
		if (adapter->AddressLength == 6)
		{
			char* macAddress = new char[18];

			sprintf_s(macAddress, 18, "%02X:%02X:%02X:%02X:%02X:%02X",
				adapter->Address[0], adapter->Address[1],
				adapter->Address[2], adapter->Address[3],
				adapter->Address[4], adapter->Address[5]);

			return macAddress;
		}

		adapter = adapter->Next;
	}

	return nullptr;
}

void App::CreateOtherMissile(const char* data)
{
	int id = 0;

	memcpy(&id, data, 1);

	int idMissile = 0;

	memcpy(&idMissile, data + 1, 1);

	XMFLOAT3 pos;

	if (id == mId)
	{
		EnterCriticalSection(&SecureTank);
		pos = m_pTank->GetFirePos();
		LeaveCriticalSection(&SecureTank);
	}
	else
		pos = m_mPlayers[id]->GetFirePos();

	Missile* newMissile = new Missile();
	newMissile->SetPosition(pos);
	newMissile->SetMesh(&mMeshMissile);
	newMissile->mId = idMissile;

	XMFLOAT3 dirShoot;

	if (id == mId)
	{
		EnterCriticalSection(&SecureTank);
		dirShoot = m_pTank->GetCanon()->transform.dir;
		LeaveCriticalSection(&SecureTank);
	}
	else
		dirShoot = m_mPlayers[id]->GetCanon()->transform.dir;

	newMissile->SetDirectoin(dirShoot);

	m_vMissiles.push_back(newMissile);
}

void App::DestroyMissile(const char* data)
{
	int id = 0;

	memcpy(&id, data, 1);

	int i = 0;
	for (Missile* missile : m_vMissiles)
	{
		if (missile->mId == id)
		{
			m_vMissiles.erase(m_vMissiles.begin() + i);
			missile->DestroyMissile();
			return;
		}
		i++;
	}
}

void App::TankDamage(const char* data)
{
	int dmg;

	memcpy(&dmg, data, 4);

	EnterCriticalSection(&SecureTank);
	m_pTank->TakeDamage(dmg);

	if (m_pTank->IsDead())
	{
		//hide
		m_pTank->ChangeVisibility(false);

		Data dead;
		dead.Init(ISDEAD);
		m_pSock->SendSecurTo(dead, (char*)ROMAIN_MAC);

		mRespawnProgress = mRespawnTime;
	}
	LeaveCriticalSection(&SecureTank);
}

void App::Dead(const char* data)
{
	int id = 0;

	memcpy(&id, data, 1);

	m_mPlayers[id]->ChangeVisibility(false);
}

void App::RespawnOthers(const char* data)
{
	int id = 0;

	memcpy(&id, data, 1);

	XMFLOAT3 pos = { 0.0f, 0.0f, 0.0f };

	memcpy(&pos, data + 1, 12);
	pos.y = 2.5f;

	if (id == mId)
	{
		EnterCriticalSection(&SecureTank);
		m_pTank->ChangeVisibility(true);
		XMFLOAT3 dif = pos - m_pTank->GetWheel()->transform.pos;

		m_pTank->AddPos(dif);
		m_pTank->ResetLife();
		LeaveCriticalSection(&SecureTank);
		cpuEngine.GetCamera()->transform.SetPosition(0.f + pos.x, 10.f + pos.y, -13.f + pos.z);
	}
	else
	{
		m_mPlayers[id]->ChangeVisibility(true);
		XMFLOAT3 dif = pos - *m_mPlayers[id]->GetPos();

		m_mPlayers[id]->AddPos(dif);
	}
}

void App::GetPoint()
{
	mScore++;
}
