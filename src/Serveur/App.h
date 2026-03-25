#pragma once

class Tank;
class PhysicManager;
class Collider;
class Missile;

struct PlayerData
{
	std::string ip;
	int id;

	XMFLOAT3 pos;
	int life;
	int score = 0;

	XMFLOAT3 color;
	
	bool isConnected;

	Tank* pTank = nullptr;
	Collider* pCollider = nullptr;

	float pingTime = 3.f;
	float pingProgress = 3.f;
};

class App
{
public:
	App();
	virtual ~App();

	static App& GetInstance() { return *s_pApp; }

	void OnStart();
	void OnUpdate();
	void OnExit();
	void OnRender(int pass);

	static void MyPixelShader(cpu_ps_io& io);

private:
	inline static App* s_pApp = nullptr;

	PhysicManager* m_pPhysicManager = nullptr;

	std::vector<Collider*> m_vColliders;

	std::vector<Missile*> m_vMissiles;

	Socket* m_pSock = nullptr;
	std::map<int, PlayerData> m_mProfils;

	std::vector<PlayerData> m_vSave;

	cpu_mesh mMeshMissile;

	cpu_mesh mMeshMap;
	cpu_material mMaterialMap;
	XMFLOAT3 mColorMap = cpu::ToColor(150, 200, 150);
	cpu_material mMaterialMap2;
	XMFLOAT3 mColorMap2 = cpu::ToColor(195, 200, 128);

	float mSize = 15.0f;

	int mIndexMissile = 0;

	CRITICAL_SECTION Players;

	//////////////////////////////////////////////////////

	XMFLOAT3 GetRandomPos();
	XMFLOAT3 GetRandomColor();

	void CreatePlayer(char* ip, int id, sockaddr_in* from);
	void LoadPlayer(int id);
	void CreateMissile(char* id);

	void Connect(const char* data, char* id, sockaddr_in* from);
	void DisconnectPlayer(char* id);
	void PosPlayer(const char* data, char* id);
	void RotationPlayer(const char* data, char* id); //not really usefull for the serv
	void Disconnect(const char* data);

	void OnCollision(Collider* us, Collider* other);
	void DeleteMissile(cpu_entity* missile);
	void DeleteCollider(cpu_entity* missile);

	bool GetPlayerWithIP(std::string ip, PlayerData& player);
	PlayerData* GetPlayerPWithIP(std::string ip);
	PlayerData* GetPlayerWithWheel(cpu_entity* entity);
	bool DataIsSave(int id);
	void LoadSaveData(int id, char* ip);

	void Dead(char* ip);
	Collider* GetCollider(cpu_entity* entity);
	void Respawn(char* ip);
	void Ping(char* ip);
};
