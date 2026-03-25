#include "pch.h"
#include "Tank.h"

#include <iostream>

using namespace Utils;

Tank::Tank()
{
	
}

Tank::~Tank()
{
}

void Tank::CreateTank(XMFLOAT3 pos, cpu_mesh* mesh, XMFLOAT3 color)
{
	//Init
	m_color = cpu::ToColor(color.x, color.y, color.z);
	std::cout << m_color.x << ".x " << m_color.y << ".y" << m_color.z << ".z" << std::endl;

	// material
	m_materialWheels.color = m_color;
	m_materialTurret.color = m_color;
	m_materialCanon.color = m_color;

	// mesh
	m_meshWheels.CreateRectangle(4.0f, 2.5f, 5.0f);
	m_meshTurret.CreateRectangle(2.5f, 2.0f, 2.5f);
	m_meshCanon.CreateRectangle(0.5f, 0.5f, 4.0f);

	// init
	m_pEntityWheels = cpuEngine.CreateEntity();
	m_pEntityWheels->pMesh = &m_meshWheels;
	m_pEntityWheels->pMaterial = &m_materialWheels;

	m_pEntityTurret = cpuEngine.CreateEntity();
	m_pEntityTurret->pMesh = &m_meshTurret;
	m_pEntityTurret->pMaterial = &m_materialTurret;

	m_pEntityCanon = cpuEngine.CreateEntity();
	m_pEntityCanon->pMesh = &m_meshCanon;
	m_pEntityCanon->pMaterial = &m_materialCanon;

	m_pFire = cpuEngine.CreateEntity();

	m_pCamera = cpuEngine.GetCamera();

	// pos
	mEcartWT = (m_pEntityWheels->transform.sca.y + m_pEntityTurret->transform.sca.y);
	mEcartTC = (m_pEntityCanon->transform.sca.z + m_pEntityTurret->transform.sca.z);

	m_pEntityWheels->transform.pos = pos;
	m_pEntityTurret->transform.pos = pos;
	m_pEntityCanon->transform.pos = pos;
	m_pEntityWheels->transform.pos.y = 2.5f;
	m_pEntityTurret->transform.pos.y = m_pEntityWheels->transform.pos.y + mEcartWT;
	m_pEntityCanon->transform.pos.y = m_pEntityTurret->transform.pos.y;
	m_pEntityCanon->transform.pos.z = m_pEntityTurret->transform.pos.z + mEcartTC;
	m_pFire->transform.pos = m_pEntityCanon->transform.pos;
	m_pFire->transform.pos.z += m_pEntityCanon->transform.sca.z * 2;

	pMeshMissile = mesh;
}

void Tank::CreateTank(XMFLOAT3 pos, XMFLOAT3 color)
{
	//Init
	m_color = cpu::ToColor(color.x, color.y, color.z);
	std::cout << m_color.x << ".x " << m_color.y << ".y" << m_color.z << ".z" << std::endl;

	// material
	m_materialWheels.color = m_color;
	m_materialTurret.color = m_color;
	m_materialCanon.color = m_color;

	// mesh
	m_meshWheels.CreateRectangle(4.0f, 2.5f, 5.0f);
	m_meshTurret.CreateRectangle(2.5f, 2.0f, 2.5f);
	m_meshCanon.CreateRectangle(0.5f, 0.5f, 4.0f);

	// init
	m_pEntityWheels = cpuEngine.CreateEntity();
	m_pEntityWheels->pMesh = &m_meshWheels;
	m_pEntityWheels->pMaterial = &m_materialWheels;

	m_pEntityTurret = cpuEngine.CreateEntity();
	m_pEntityTurret->pMesh = &m_meshTurret;
	m_pEntityTurret->pMaterial = &m_materialTurret;

	m_pEntityCanon = cpuEngine.CreateEntity();
	m_pEntityCanon->pMesh = &m_meshCanon;
	m_pEntityCanon->pMaterial = &m_materialCanon;

	m_pFire = cpuEngine.CreateEntity();

	m_pCamera = cpuEngine.GetCamera();

	// pos
	mEcartWT = (m_pEntityWheels->transform.sca.y + m_pEntityTurret->transform.sca.y);
	mEcartTC = (m_pEntityCanon->transform.sca.z + m_pEntityTurret->transform.sca.z);

	m_pEntityWheels->transform.pos = pos;
	m_pEntityWheels->transform.pos.y = 2.5f;
	m_pEntityTurret->transform.pos.y = m_pEntityWheels->transform.pos.y + mEcartWT;
	m_pEntityCanon->transform.pos.y = m_pEntityTurret->transform.pos.y;
	m_pEntityCanon->transform.pos.z = m_pEntityTurret->transform.pos.z + mEcartTC;
	m_pFire->transform.pos = m_pEntityCanon->transform.pos;
	m_pFire->transform.pos.z += m_pEntityCanon->transform.sca.z * 2;
}

void Tank::DestroyTank()
{
	m_pEntityWheels = cpuEngine.Release(m_pEntityWheels);
	m_pEntityTurret = cpuEngine.Release(m_pEntityTurret);
	m_pEntityCanon = cpuEngine.Release(m_pEntityCanon);
	m_pFire = cpuEngine.Release(m_pFire);
}

void Tank::UpdateTank()
{
	if (IsDead() == true)
		return;

	// DeltaTime
	float dt = cpuTime.delta;

	mPosTurret = m_pEntityTurret->transform.pos;

	// Input
	if (cpuInput.IsKey('Q'))
	{
		m_pEntityWheels->transform.AddYPR(-dt);

	}
	if (cpuInput.IsKey('D'))
	{
		m_pEntityWheels->transform.AddYPR(dt);

	}
	if (cpuInput.IsKey('S'))
	{
		m_pEntityWheels->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityTurret->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityCanon->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pFire->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pCamera->transform.pos -= m_pEntityWheels->transform.dir * dt * mSpeed;
	}
	if (cpuInput.IsKey('Z'))
	{
		m_pEntityWheels->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityTurret->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pEntityCanon->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pFire->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
		m_pCamera->transform.pos += m_pEntityWheels->transform.dir * dt * mSpeed;
	}


	IsIn(m_pEntityWheels->transform.pos);


	RotateTank(dt);
}

void Tank::RotateTank(float dt)
{
	if (cpuInput.IsKey(VK_LEFT))
	{
		mAngleLR -= 1.f * dt;
		m_pEntityTurret->transform.AddYPR(-1.f * dt);

		XMFLOAT3 rotateFire = { mPosTurret.x, m_pFire->transform.pos.y, mPosTurret.z};

		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_VEC3_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);

		XMFLOAT3 rotateCanon = {mPosTurret.x, m_pEntityCanon->transform.pos.y, mPosTurret.z};

		m_pEntityCanon->transform.OrbitAroundAxis(rotateCanon, CPU_VEC3_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);


		XMFLOAT3 centerRotat = { mPosTurret.x, m_pCamera->transform.pos.y, mPosTurret.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_VEC3_UP, 13.f, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
	}
	if (cpuInput.IsKey(VK_RIGHT))
	{
		mAngleLR += 1.f * dt;
		m_pEntityTurret->transform.AddYPR(1.f * dt);

		XMFLOAT3 rotateFire = { mPosTurret.x, m_pFire->transform.pos.y, mPosTurret.z };


		m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_VEC3_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), mAngleLR);

		XMFLOAT3 rotateCanon = { mPosTurret.x, m_pEntityCanon->transform.pos.y, mPosTurret.z };

		m_pEntityCanon->transform.OrbitAroundAxis(rotateCanon, CPU_VEC3_UP, -mEcartTC, mAngleLR);
		m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

		XMFLOAT3 centerRotat = { mPosTurret.x, m_pCamera->transform.pos.y, mPosTurret.z };

		m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_VEC3_UP, 13.f, mAngleLR);
		m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
	}

	std::cout << mAngleLR << std::endl;
	if (cpuInput.IsKey(VK_UP))
	{
		mAngleUD -= 1.f * dt;
		if (mAngleUD < - XM_PI / 5)
			mAngleUD = -XM_PI / 5;
		else
		{
			m_pFire->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC + m_pEntityCanon->transform.sca.z * 2, mAngleUD);
			m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC, mAngleUD);
			m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);
		}
	}
	if (cpuInput.IsKey(VK_DOWN))
	{
		mAngleUD += 1.f * dt;
		if (mAngleUD > 0)
			mAngleUD = 0;
		else
		{
			m_pFire->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC + m_pEntityCanon->transform.sca.z * 2, mAngleUD);
			m_pEntityCanon->transform.OrbitAroundAxis(m_pEntityTurret->transform.pos, m_pEntityTurret->transform.right, mEcartTC, mAngleUD);
			m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);
		}
	}
}

void Tank::TakeDamage(int dmg)
{
	mLife -= dmg;
}

bool Tank::IsDead()
{
	if (mLife <= 0)
		return true;

	return false;
}

void Tank::IsIn(XMFLOAT3& pos)
{
	XMFLOAT3 dif = { 0.f, 0.f, 0.f };

	if (pos.x <= -300.f)
	{
		dif.x = 0.1f + abs(pos.x) - 300.f;
	}
	else if (pos.x >= 300.f)
	{
		dif.x = -0.1f - pos.x + 300.f;
	}
	if (pos.z <= -300.f)
	{
		dif.z = 0.1f + abs(pos.z) - 300.f;
	}	
	else if (pos.z >= 300.f)
	{
		dif.z = -0.1f - pos.z + 300.f;
	}

	AddPos(dif);

	cpuEngine.GetCamera()->transform.pos += dif;

	return;
}

void Tank::AddPos(XMFLOAT3 add)
{
	m_pEntityCanon->transform.pos += add;
	m_pEntityTurret->transform.pos += add;
	m_pEntityWheels->transform.pos += add;
	m_pFire->transform.pos += add;
}

void Tank::ChangeVisibility(bool change)
{
	m_pEntityWheels->visible = change;
	m_pEntityTurret->visible = change;
	m_pEntityCanon->visible = change;
}

void Tank::AimAtPoint(XMFLOAT3 point)
{
	//Rotate turret
	m_pEntityTurret->transform.LookAt(point.x, m_pEntityTurret->transform.pos.y, point.z);

	float newAngle = Utils::AngleBetween({ 0.f, 0.f, 1.f }, m_pEntityTurret->transform.dir);

	XMFLOAT3 rotateFire = { mPosTurret.x, m_pFire->transform.pos.y, mPosTurret.z };

	m_pFire->transform.OrbitAroundAxis(rotateFire, CPU_VEC3_UP, -(mEcartTC + m_pEntityCanon->transform.sca.z * 2), newAngle);

	XMFLOAT3 rotateCanon = { mPosTurret.x, m_pEntityCanon->transform.pos.y, mPosTurret.z };

	m_pEntityCanon->transform.OrbitAroundAxis(rotateCanon, CPU_VEC3_UP, -mEcartTC, newAngle);
	m_pEntityCanon->transform.LookAt(m_pFire->transform.pos.x, m_pFire->transform.pos.y, m_pFire->transform.pos.z);

	XMFLOAT3 centerRotat = { mPosTurret.x, m_pCamera->transform.pos.y, mPosTurret.z };

	m_pCamera->transform.OrbitAroundAxis(centerRotat, CPU_VEC3_UP, 13.f, newAngle);
	m_pCamera->transform.LookAt(m_pEntityTurret->transform.pos.x, m_pEntityTurret->transform.pos.y + 5.0f, m_pEntityTurret->transform.pos.z);
}