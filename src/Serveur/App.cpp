#include "pch.h"
#include <stdlib.h>

using namespace Utils;

App::App()
{
	s_pApp = this;
	CPU_CALLBACK_START(OnStart);
	CPU_CALLBACK_UPDATE(OnUpdate);
	CPU_CALLBACK_EXIT(OnExit);
	CPU_CALLBACK_RENDER(OnRender);

	srand(time(NULL));
}

App::~App()
{
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

DWORD WINAPI GetMSG(LPVOID lpParam)
{
	Serveur* sock = (Serveur*)lpParam;

	while (true)
	{
		sock->RecFrom();
	}

	return 1;
}

void App::OnStart()
{
	// YOUR CODE HERE
	SOCKETS::Start();

	m_pSock = new Serveur;
	m_pSock->InitADDR(SERVER_PC, 1888);

	m_pSock->LinkCmdFunc(CONNECT, [this](const char* data, char* id, sockaddr_in* from) {this->Connect(data, id, from);});
	m_pSock->LinkCmdFunc(POS_PLAYER, [this](const char* data, char* id, sockaddr_in* from) {this->PosPlayer(data, id);});
	m_pSock->LinkCmdFunc(ALLROTATION, [this](const char* data, char* id, sockaddr_in* from) {this->RotationPlayer(data, id);});
	m_pSock->LinkCmdFunc(CREATEMISSILE, [this](const char* data, char* id, sockaddr_in* from) {this->CreateMissile(id);});
	m_pSock->LinkCmdFunc(DISCONNECT, [this](const char* data, char* id, sockaddr_in* from) {this->DisconnectPlayer(id);});
	m_pSock->LinkCmdFunc(ISDEAD, [this](const char* data, char* id, sockaddr_in* from) {this->Dead(id);});
	m_pSock->LinkCmdFunc(RESPAWN, [this](const char* data, char* id, sockaddr_in* from) {this->Respawn(id);});
	m_pSock->LinkCmdFunc(PING, [this](const char* data, char* id, sockaddr_in* from) {this->Ping(id);});

	m_pSock->SetId((char*)ROMAIN_MAC);

	m_pPhysicManager = new PhysicManager;

	HANDLE thread = CreateThread(NULL, NULL, GetMSG, m_pSock, NULL, NULL);

	mMeshMissile.CreateSphere(0.5f, 12, 12, cpu::ToColor(0, 0, 0));

	// Map
	mMeshMap.CreatePlane(mSize, mSize, mColorMap);
	mMaterialMap.color = mColorMap;
	mMaterialMap2.color = mColorMap2;

	int width = 20;
	int length = 20;

	for (int i = -width; i < width; i++)
	{
		for (int j = -length; j < length; j++)
		{
			cpu_entity* floor = cpuEngine.CreateEntity();
			floor->pMesh = &mMeshMap;
			floor->transform.pos = { mSize + (mSize * i), 0.f, mSize + (mSize * j) };
			floor->transform.AddYPR(0.f, XM_PI / 2);

			if ((i + j) % 2 == 0)
				floor->pMaterial = &mMaterialMap;
			else
				floor->pMaterial = &mMaterialMap2;
		}
	}

	cpuEngine.GetCamera()->transform.SetPosition(0.f, 10.f, -13.f);
	cpuEngine.GetCamera()->far = 1000; //a revoir
	cpuEngine.GetCamera()->UpdateProjection();

	InitializeCriticalSection(&Players);
}

void App::OnUpdate()
{
	// YOUR CODE HERE
	float dt = cpuTime.delta;

	m_pSock->Update(dt);

	for (int i = m_vMissiles.size() - 1; i >= 0; i--)
	{
		if (m_vMissiles[i]->GetEntity()->transform.pos.y < -1.f)
		{
			DeleteMissile(m_vMissiles[i]->GetEntity());			
		}
	}

	std::vector<char*> toDestroy;

	EnterCriticalSection(&Players);
	for (auto& [key, playerData] : m_mProfils)
	{
		//send ping
		Data ping;
		ping.Init(PING);

		m_pSock->SendTo(ping, playerData.ip);

		//check ping
		playerData.pingProgress -= dt;
		std::cout << playerData.pingProgress << std::endl;

		if (playerData.pingProgress <= 0)
		{
			toDestroy.push_back((char*)playerData.ip.c_str());
		}
	}

	for (char* ip : toDestroy)
	{
		DisconnectPlayer(ip);
	}
	LeaveCriticalSection(&Players);
	m_pPhysicManager->CheckCollision(m_vColliders);
}

void App::OnExit()
{
	// YOUR CODE HERE
	SOCKETS::Release();
	DeleteCriticalSection(&Players);
}

void App::OnRender(int pass)
{
	// YOUR CODE HERE
}

void App::MyPixelShader(cpu_ps_io& io)
{
	// YOUR CODE HERE
	io.color = io.p.color;
}

XMFLOAT3 App::GetRandomPos()
{
	bool foundPos = false;
	XMFLOAT3 vector;
	srand(time(NULL));

	while (!foundPos)
	{
		int range = 300 - (-300) + 1;
		vector.x = rand() % range - 300;
		vector.y = 0.f;
		vector.z = rand() % range - 300;

		if (m_mProfils.size() == 0) return vector;

		//verify pos
		for (auto [key, player] : m_mProfils)
		{
			if (player.pTank->GetWheel() == nullptr) continue;

			float distance = Utils::Distance(*player.pTank->GetPos(), vector);

			if (distance > 15.f)
				foundPos = true;
		}
	}

	return vector;
}

XMFLOAT3 App::GetRandomColor()
{
	XMFLOAT3 vector;
	srand(time(NULL));

	int range = 255 - 0 + 1;
	vector.x = rand() % range;
	vector.y = rand() % range;
	vector.z = rand() % range;

	Normalize(vector);

	return vector;
}

void App::CreatePlayer(char* ip, int id, sockaddr_in* from)
{
	PlayerData newData;

	newData.pos = GetRandomPos(); //spawn aleatoir
	newData.life = 50.f;
	newData.color = GetRandomColor();
	std::cout << newData.color.x << std::endl;
	newData.isConnected = true;
	newData.id = id;
	newData.ip = ip;

	newData.pTank = new Tank;
	newData.pTank->CreateTank(newData.pos, &mMeshMissile, newData.color);

	EnterCriticalSection(&Players);
	m_mProfils[id] = newData;
	LeaveCriticalSection(&Players);

	m_pSock->CreateProfils(ip, *from);

	Collider* newCollider = new Collider;
	newCollider->m_pGeoCollider = newData.pTank->GetTurret();
	newCollider->mRayon = 2.f;
	newCollider->mType = ColliderType::Player;
	newCollider->m_fCollision = [this](Collider* us, Collider* other) {this->OnCollision(us, other);};

	newData.pCollider = newCollider;
	m_vColliders.push_back(newCollider);

	//Send creation
	Data data;
	data.Init(CREATE, { &newData.pos, &newData.life, &newData.color }, { Type::TYPE_XMFLOAT3, TYPE_INT1, TYPE_XMFLOAT3 });
	m_pSock->SendSecurTo(data, ip);

	EnterCriticalSection(&Players);
	for (auto [key, player] : m_mProfils)
	{
		if (key != id)
		{
			Data data2;
			data2.Init(CREATEOTHER, { &id, &newData.pos, &newData.color }, {TYPE_INT1, TYPE_XMFLOAT3, TYPE_XMFLOAT3});

			m_pSock->SendSecurTo(data2, player.ip);

			Data data3;
			int idOther = key;
			data3.Init(CREATEOTHER, { &idOther, player.pTank->GetPos(), &player.color}, {TYPE_INT1, TYPE_XMFLOAT3, TYPE_XMFLOAT3});

			m_pSock->SendSecurTo(data3, ip);
		}
	}
	LeaveCriticalSection(&Players);
}

void App::LoadPlayer(int id)
{
	PlayerData* playerData = &m_mProfils[id];

	playerData->pos = GetRandomPos();

	playerData->pTank = new Tank;
	playerData->pTank->CreateTank(playerData->pos, playerData->color);

	Collider* newCollider = new Collider;
	playerData->pCollider = newCollider;
	newCollider->m_pGeoCollider = playerData->pTank->GetTurret();
	
	newCollider->mRayon = 2.f;
	newCollider->mType = ColliderType::Player;
	newCollider->m_fCollision = [this](Collider* us, Collider* other) {this->OnCollision(us, other);};	

	m_vColliders.push_back(newCollider);

	for (auto [key, player] : m_mProfils)
	{
		if (key != id)
		{
			Data data2;
			data2.Init(CREATEOTHER, { &id, &playerData->pos, &playerData->color }, { TYPE_INT1, TYPE_XMFLOAT3, TYPE_XMFLOAT3 });

			m_pSock->SendSecurTo(data2, player.ip);

			Data data3;
			int idOther = key;
			data3.Init(CREATEOTHER, { &idOther, player.pTank->GetPos(), &player.color }, { TYPE_INT1, TYPE_XMFLOAT3, TYPE_XMFLOAT3 });

			m_pSock->SendSecurTo(data3, playerData->ip);
		}
	}
}

void App::CreateMissile(char* ip)
{
	PlayerData player;
	GetPlayerWithIP(ip, player);

	XMFLOAT3 pos = player.pTank->GetFirePos();

	Missile* newMissile = new Missile();
	newMissile->SetPosition(pos);
	newMissile->SetMesh(&mMeshMissile);
	newMissile->mId = mIndexMissile;
	newMissile->SetOwner(player.pTank->GetWheel());
	mIndexMissile++;

	XMFLOAT3 dirShoot = player.pTank->GetCanon()->transform.dir;

	newMissile->SetDirectoin(dirShoot);

	Collider* newCollider = new Collider;
	newCollider->m_pGeoCollider = newMissile->GetEntity();
	newCollider->mRayon = 0.5f;
	newCollider->mType = ColliderType::Missile;
	newCollider->m_fCollision = [this](Collider* us, Collider* other) {this->OnCollision(us, other);};

	m_vColliders.push_back(newCollider);
	m_vMissiles.push_back(newMissile);

	EnterCriticalSection(&Players);
	for (auto [key, pl] : m_mProfils)
	{
		int playerId = player.id;

		Data missile;
		missile.Init(CREATEOTHERMISSILE, { &playerId, &newMissile->mId}, {TYPE_INT1, TYPE_INT1});

		m_pSock->SendTo(missile, pl.ip);
	}
	LeaveCriticalSection(&Players);
}

void App::Connect(const char* data, char* ip, sockaddr_in* from)
{
	int tempId = 0;

	memcpy(&tempId, data, 1);
	
	EnterCriticalSection(&Players);
	if (m_mProfils.contains(tempId) && m_mProfils[tempId].isConnected)
	{
		//int newId = 0;
			//bool newIdFound = false;
			//while (!newIdFound)
			//{
			//	if (!m_mProfils.contains(newId))
			//	{
			//		newIdFound = true;
			//		Data retry;
			//		retry.Init(ID_ATRIBUTION, {&newId}, {TYPE_INT1});

			//		CreatePlayer(newId, from);

			//		m_pSock->SendSecurTo(retry, newId);
			//	}

			//	newId++;
			//}
		LeaveCriticalSection(&Players);
		std::cout << "ID already connected, new id atributed" << std::endl;
		//relancer la co
		Data fail;
		fail.Init(ALREADYCONNECTED);

		m_pSock->CreateProfils(ip, *from);

		m_pSock->SendSecurTo(fail, ip);

		return;
	}
	else if (DataIsSave(tempId))
	{
		LeaveCriticalSection(&Players);
		//spawn + send data
		LoadSaveData(tempId, ip);

		EnterCriticalSection(&Players);
		PlayerData* playerData = GetPlayerPWithIP(ip);

		playerData->isConnected = true;
		LoadPlayer(tempId);
		playerData->ip = ip;
		m_pSock->CreateProfils(ip, *from);
		std::cout << "ID connected to server, sending start data" << std::endl;

		Data send;
		send.Init(SENDDATA, { &playerData->pos, &playerData->life, &playerData->color, &playerData->score }, { TYPE_XMFLOAT3, TYPE_INT1, TYPE_XMFLOAT3, TYPE_INT4 });
		LeaveCriticalSection(&Players);
		m_pSock->SendSecurTo(send, ip);
		return;
	}
	else
	{
		LeaveCriticalSection(&Players);
		//spawn avec init tank

		CreatePlayer(ip, tempId, from);
		std::cout << "ID created and connected to server" << std::endl;
		return;
	}
}

void App::DisconnectPlayer(char* ip)
{
	//int id = Convert::ConvertToInt1(data);

	std::cout << "player " << ip << " disconnected" << std::endl;
	
	PlayerData* pPlayer = GetPlayerPWithIP(ip);
	pPlayer->isConnected = false;

	m_vSave.push_back(*pPlayer);

	DeleteCollider(pPlayer->pTank->GetWheel());
	pPlayer->pTank->DestroyTank();

	m_pSock->DeleteProfils(ip);

	EnterCriticalSection(&Players);
	PlayerData copy;
	GetPlayerWithIP(ip, copy);
	m_mProfils.erase(copy.id);

	for (auto [key, pl] : m_mProfils)
	{
		Data data;
		data.Init(DISCONNECTOTHER, { &copy.id }, { TYPE_INT1 });

		m_pSock->SendSecurTo(data, pl.ip);
	}
	LeaveCriticalSection(&Players);
}

void App::PosPlayer(const char* data, char* id)
{
	XMFLOAT3 pos = Convert::ConvertToXMFLOAT3(data);

	EnterCriticalSection(&Players);
	PlayerData player;
	if (GetPlayerWithIP(id, player))
	{
		XMFLOAT3 depl = pos - *player.pTank->GetPos();

		player.pTank->AddPos(depl);

		for (auto [key, pl] : m_mProfils)
		{
			if (key != player.id)
			{
				Data dataPos;
				dataPos.Init(POSOTHER, { &player.id, &pos }, { TYPE_INT1, TYPE_XMFLOAT3 });

				int id = 0;

				memcpy(&id, dataPos.GetByte(), 1);

				m_pSock->SendTo(dataPos, pl.ip);
			}
		}
	}
	LeaveCriticalSection(&Players);
}

void App::RotationPlayer(const char* data, char* ip)
{
	XMFLOAT4 quatW = { 0.f, 0.f, 0.f, 0.f };
	XMFLOAT4 quatT = { 0.f, 0.f, 0.f, 0.f };
	XMFLOAT4 quatC = { 0.f, 0.f, 0.f, 0.f };

	XMFLOAT3 posC = { 0.f, 0.f, 0.f };
	XMFLOAT3 posF = { 0.f, 0.f, 0.f };

	memcpy(&quatW, data, 16);
	memcpy(&quatT, data + 16, 16);
	memcpy(&quatC, data + 32, 16);
	memcpy(&posC, data + 48, 12);
	memcpy(&posF, data + 60, 12);

	EnterCriticalSection(&Players);
	PlayerData player;
	if (GetPlayerWithIP(ip, player))
	{
		player.pTank->GetWheel()->transform.quat = quatW;
		player.pTank->GetWheel()->transform.SetRotationFromQuaternion();

		player.pTank->GetTurret()->transform.quat = quatT;
		player.pTank->GetTurret()->transform.SetRotationFromQuaternion();

		player.pTank->GetCanon()->transform.quat = quatC;
		player.pTank->GetCanon()->transform.SetRotationFromQuaternion();
		player.pTank->GetCanon()->transform.pos = posC;

		player.pTank->GetFire()->transform.pos = posF;

		//Send to other player
		for (auto [key, pl] : m_mProfils)
		{
			if (key != player.id)
			{
				int idOther = player.id;
				Data rot;
				rot.Init(ALLROTATIONOTHER, { &idOther, &quatW, &quatT, &quatC, &posC }, { TYPE_INT1, TYPE_XMFLOAT4, TYPE_XMFLOAT4 , TYPE_XMFLOAT4 , TYPE_XMFLOAT3 });

				m_pSock->SendTo(rot, pl.ip);
			}
		}
	}
	LeaveCriticalSection(&Players);
}

void App::Disconnect(const char* data)
{
	int id = Convert::ConvertToInt1(data);

}

void App::OnCollision(Collider* us, Collider* other)
{
	if (other->mType == ColliderType::Missile)
	{
		std::cout << "Player ... take damage" << std::endl;
		if (us->mType == ColliderType::Player)
		{
			int damage;

			bool isDead = false;

			for (auto& [key, player] : m_mProfils)
			{
				if (player.pTank->GetTurret() == us->m_pGeoCollider)
				{
					std::cout << "Player ... got damage" << std::endl;

					damage = 20;

					player.pTank->TakeDamage(damage);
					player.life -= 20;

					if (player.life <= 0)
						isDead = true;

					Data data;
					data.Init(TOOKDAMAGE, { &damage }, { TYPE_INT4 });

					m_pSock->SendSecurTo(data, player.ip);
				}
			}

			for (Missile* missile : m_vMissiles)
			{
				if (missile->GetEntity() == other->m_pGeoCollider)
				{
					if (isDead)
					{
						int id = GetPlayerWithWheel(missile->GetyOwner())->id;

						m_mProfils[id].score++;

						Data score;
						score.Init(GETPOINT);

						m_pSock->SendSecurTo(score, m_mProfils[id].ip);
					}

					Data data;
					data.Init(DESTROYMISSILE, { &missile->mId }, { TYPE_INT1 });

					EnterCriticalSection(&Players);
					for (auto [key, player] : m_mProfils)
					{
						m_pSock->SendSecurTo(data, player.ip);
					}
					std::cout << "send destroy missile" << std::endl;
					LeaveCriticalSection(&Players);
				}
			}

			DeleteMissile(other->m_pGeoCollider);
		}
	}
}

void App::DeleteMissile(cpu_entity* missile)
{
	DeleteCollider(missile);

	int i = 0;
	for (Missile* pMissile : m_vMissiles)
	{
		if (pMissile->GetEntity() == missile)
		{
			m_vMissiles[i]->DestroyMissile();
			m_vMissiles.erase(m_vMissiles.begin() + i);
			return;
		}

		i++;
	}
}

void App::DeleteCollider(cpu_entity* missile)
{
	int j = 0;
	for (Collider* collider : m_vColliders)
	{
		if (collider->m_pGeoCollider == missile)
		{
			m_vColliders.erase(m_vColliders.begin() + j);
			return;
		}
		j++;
	}
}

bool App::GetPlayerWithIP(std::string ip, PlayerData& player)
{
	EnterCriticalSection(&Players);
	for (auto [key, pl] : m_mProfils)
	{
		if (pl.ip == ip)
		{
			LeaveCriticalSection(&Players);
			player = pl;
			return true;
		}
	}
	LeaveCriticalSection(&Players);

	return false;
}

PlayerData* App::GetPlayerPWithIP(std::string ip)
{
	EnterCriticalSection(&Players);
	for (auto& [key, pl] : m_mProfils)
	{
		if (pl.ip == ip)
		{
			LeaveCriticalSection(&Players);
			return &pl;
		}
	}
	LeaveCriticalSection(&Players);

	return nullptr;
}

PlayerData* App::GetPlayerWithWheel(cpu_entity* entity)
{
	EnterCriticalSection(&Players);
	for (auto& [key, pl] : m_mProfils)
	{
		if (pl.pTank->GetWheel() == entity)
		{
			LeaveCriticalSection(&Players);
			return &pl;
		}
	}
	LeaveCriticalSection(&Players);

	return nullptr;
}

bool App::DataIsSave(int id)
{
	for (PlayerData player : m_vSave)
	{
		if (player.id == id)
			return true;
	}
	return false;
}

void App::LoadSaveData(int id, char* ip)
{
	int i = 0;
	for (PlayerData player : m_vSave)
	{
		if (player.id == id)
		{
			EnterCriticalSection(&Players);
			m_mProfils[id] = player;
			m_mProfils[id].ip = ip;
			LeaveCriticalSection(&Players);
			m_vSave.erase(m_vSave.begin() + i);

			return;
		}
		i++;
	}
}

void App::Dead(char* ip)
{
	PlayerData player;
	GetPlayerWithIP(ip, player);
	player.pTank->ChangeVisibility(false);
	GetCollider(player.pTank->GetTurret())->mIsActive = false;

	for (auto [key, tank] : m_mProfils)
	{
		if (key != player.id)
		{
			Data l;
			l.Init(OTHERPLAYERDEAD, { &player.id }, { TYPE_INT1 });

			m_pSock->SendSecurTo(l, tank.ip);
		}
	}
}

Collider* App::GetCollider(cpu_entity* entity)
{
	for (Collider* collider : m_vColliders)
	{
		if (collider->m_pGeoCollider == entity)
		{
			return collider;
		}
	}
	return nullptr;
}

void App::Respawn(char* ip)
{
	PlayerData player;
	GetPlayerWithIP(ip, player);
	player.pTank->ChangeVisibility(true);

	GetCollider(player.pTank->GetTurret())->mIsActive = true;

	// generer pos aleatoire
	XMFLOAT3 spawn = GetRandomPos();

	Data newPos;
	newPos.Init(RESPAWNOTHER, { &player.id, &spawn }, { TYPE_INT1, TYPE_XMFLOAT3 });

	for (auto [key, pla] : m_mProfils)
	{
		m_pSock->SendSecurTo(newPos, pla.ip);
	}
	std::cout << "send respawn" << std::endl;
}

void App::Ping(char* ip)
{
	PlayerData* player = GetPlayerPWithIP(ip);

	if (player != nullptr)
	{
		player->pingProgress = player->pingTime;
	}
}
