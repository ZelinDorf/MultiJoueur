#pragma once

class Socket;
class Tank;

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

	cpu_font mFont;

	cpu_mesh mMeshMissile;

	float mShootTime = 1.0f;
	float mShootProgress = 0.0f;

	float mRespawnTime = 3.0f;
	float mRespawnProgress = 0.0f;

	cpu_mesh mMeshMap;
	cpu_material mMaterialMap;
	XMFLOAT3 mColorMap = cpu::ToColor(150, 200, 150);
	cpu_material mMaterialMap2; 
	XMFLOAT3 mColorMap2 = cpu::ToColor(195, 200, 128);

	float mSize = 15.0f;

	Tank* m_pTank = nullptr;

	CRITICAL_SECTION SecureTank;

	std::map<int, Tank*> m_mPlayers;

	float mPingServeurTime = 3.f;
	float mPingServeurProgress = 3.f;

	XMFLOAT3 mCurrentShootPos;

	int mScore = 0;

	////////////////////////////////////////////:
	//Login

	bool mIsConnected = false;

	Socket* m_pSock = nullptr;

	InputText mTextInput;
	//InputText mNickname;


	int mId = -1;
	//const char* mPseudo = nullptr;
	const char* mIP = nullptr;

	////////////////////////////////////////////
	void Connection();

	void Shooting(float dt);
	std::vector<Missile*> m_vMissiles;

	void Respawn(float dt);

	void Create(const char* data);
	void CreateOther(const char* data);
	void UpdatePosOther(const char* data, char* ip);
	void AllRotationOther(const char* data);
	void DisconnectOther(const char* data);
	void RetryConnexion();
	void GetStartStat(const char* data);

	void SetNewId(const char* data);
	void Disconnect();
	void Ping();

	char* GetMac();
	void CreateOtherMissile(const char* data);
	void DestroyMissile(const char* data);
	void TankDamage(const char* data);
	void Dead(const char* data);
	void RespawnOthers(const char* data);
	void GetPoint();
};
