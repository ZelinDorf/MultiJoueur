#pragma once
#include "pch.h"

struct ColliderType
{
	enum  Type {
		Default,
		Player,
		Missile
	};
};

class Collider
{
public:
	float mRayon = 0.0f;

	int mType = ColliderType::Default;

	cpu_entity* m_pGeoCollider;

	bool mBounce = false;
	bool mIsStatic = true;
	bool mIsActive = true;
	//XMFLOAT3* m_pVelocity;

	//XMFLOAT3 mForce = { 0.0f, 0.0f, 0.0f };

	//XMFLOAT3 mOffset = { 0.0f, 0.0f, 0.0f };

	std::vector<int> m_vNoCollideWith;

	//virtual void OnCollision(Collider* other) {};

	std::function<void(Collider* us, Collider* other)> m_fCollision;

	XMFLOAT3 GetPosition() { return m_pGeoCollider->transform.pos; }
	//XMFLOAT3 GetPositionWithOffset() { return m_pGeoCollider->GetPosition() + mOffset; }
	//void SetPosition(XMFLOAT3 pos) { m_pGeoCollider->SetPosition(pos); }
	//void SetOffset(XMFLOAT3 offset) { mOffset = offset; }

	float GetRayon() { return mRayon; }
	bool IsStatic() { return mIsStatic; }
	bool IsBounce() { return mBounce; }
	//bool IsType(int type) { return mType == type; }

	//XMFLOAT3* GetVelocity() { return m_pVelocity; }
	//int GetType() { return mType; }
};