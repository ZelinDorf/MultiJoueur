#pragma once

class Missile
{
	cpu_entity* m_pEntity;

	cpu_material mMaterial;

	cpu_fsm<Missile>* m_pFSM;

	cpu_entity* m_pOwner;


	float mSpeed = 95.0f;

public:
	int mId = 0;

	Missile();
	~Missile();

	void SetMesh(cpu_mesh* mesh) { m_pEntity->pMesh = mesh; }

	void DestroyMissile();

	void UpdateMissile();

	void SetPosition(XMFLOAT3 pos);
	XMFLOAT3 GetPositon();
	void SetDirectoin(XMFLOAT3 dir);
	XMFLOAT3 GetDirection();
	cpu_entity* GetEntity() { return m_pEntity; }

	void SetOwner(cpu_entity* owner) { m_pOwner = owner; }
	cpu_entity* GetyOwner() { return m_pOwner; }
};

struct StateMissileGlobal
{
	void OnEnter(Missile& cur, int from) {};
	void OnExecute(Missile& cur);
	void OnExit(Missile& cur, int to) {};
};