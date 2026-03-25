#pragma once
#include "pch.h"
#include "Missile.h"

class Tank
{
	cpu_entity* m_pEntityWheels = nullptr;
	cpu_entity* m_pEntityTurret = nullptr;
	cpu_entity* m_pEntityCanon = nullptr;
	cpu_entity* m_pFire = nullptr;

	cpu_camera* m_pCamera = nullptr;

	// Ressources
	cpu_mesh m_meshWheels;
	cpu_mesh m_meshTurret;
	cpu_mesh m_meshCanon;
	cpu_material m_materialWheels;
	cpu_material m_materialTurret;
	cpu_material m_materialCanon;
	cpu_mesh* pMeshMissile = nullptr;

	XMFLOAT3 m_color;	// mettre en aleatoire et garder pour le respawn sur un .txt

	// variables
	XMFLOAT3 mPosTurret;

	int mLife = 50.0f;
	int mMaxLife = 50.0f;

	float mSpeed = 10.0f;

	float mAngleLR = 0.0f;
	float mTankLR = 0.0f;
	float mAngleUD = 0.0f;

	float mEcartWT = 0.0f;
	float mEcartTC = 0.0f;

public:
	Tank();
	~Tank();

	void CreateTank(XMFLOAT3 pos, XMFLOAT3 color);
	void CreateTank(XMFLOAT3 pos, cpu_mesh* mesh, XMFLOAT3 color);
	void DestroyTank();


	void UpdateTank();
	void RotateTank(float dt);

	float GetLife() { return mLife; }
	float GetMaxLife() { return mMaxLife; }
	void TakeDamage(int dmg);
	bool IsDead();
	void IsIn(XMFLOAT3& pos);
	bool IsVisible() { return m_pEntityWheels->visible; }

	XMFLOAT4 GetRotationWheel() { return m_pEntityWheels->transform.quat; }
	XMFLOAT4 GetRotationTurret() { return m_pEntityTurret->transform.quat; }
	XMFLOAT4 GetRotationCanon() { return m_pEntityCanon->transform.quat; }

	XMFLOAT3* GetPos() { return &m_pEntityTurret->transform.pos; }
	void AddPos(XMFLOAT3 add);
	XMFLOAT3* GetCanonPos() { return &m_pEntityCanon->transform.pos; }
	XMFLOAT3 GetFirePos() { return m_pFire->transform.pos; }
	cpu_entity* GetWheel() { return m_pEntityWheels; }
	cpu_entity* GetTurret() { return m_pEntityTurret; }
	cpu_entity* GetCanon() { return m_pEntityCanon; }

	XMFLOAT3 GetColor() { return m_color; }
	cpu_entity* GetFire() { return m_pFire; }

	void ChangeVisibility(bool change);
	void ResetLife() { mLife = mMaxLife; }
	void SetLife(int newLife) { mLife = newLife; }

	void AimAtPoint(XMFLOAT3 point);
};
