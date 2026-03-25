#include "pch.h"
#include "Missile.h"

#include <iostream>

Missile::Missile()
{
	mMaterial.color = cpu::ToColor(0, 0, 0);

	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMaterial = &mMaterial;

	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->SetGlobal<StateMissileGlobal>();
}

Missile::~Missile()
{
}

void Missile::DestroyMissile()
{
	cpuEngine.Release(m_pFSM);
	m_pEntity = cpuEngine.Release(m_pEntity);
	delete this;
}

void Missile::UpdateMissile()
{
	// DeltaTime
	float dt = cpuTime.delta;

	if (m_pEntity != NULL)
	{
		m_pEntity->transform.Move(mSpeed * dt);

		m_pEntity->transform.dir.y -= (9.80665f * dt) / 75;

		XMFLOAT3 newDir = m_pEntity->transform.dir;

		float length = sqrtf(newDir.x * newDir.x + newDir.y * newDir.y + newDir.z * newDir.z);

		if (length > 0.0f)
		{
			newDir.x /= length;
			newDir.y /= length;
			newDir.z /= length;
		}

		m_pEntity->transform.dir = newDir;
	}
}

void Missile::SetPosition(XMFLOAT3 pos)
{
	m_pEntity->transform.pos = pos;
}

XMFLOAT3 Missile::GetPositon()
{
	return m_pEntity->transform.pos;
}

void Missile::SetDirectoin(XMFLOAT3 dir)
{
	m_pEntity->transform.dir = dir;
}

XMFLOAT3 Missile::GetDirection()
{
	return m_pEntity->transform.dir;
}

///StateMachine

void StateMissileGlobal::OnExecute(Missile& cur) 
{
	cur.UpdateMissile();
};