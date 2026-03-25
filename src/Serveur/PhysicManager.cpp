#include "pch.h"
#include "PhysicManager.h"

#include "Collider.h"

using namespace Utils;

//bool PhysicManager::CanCollideWith(Collider* collider1, Collider* collider2)
//{
//	for (int type : collider1->m_vNoCollideWith)
//	{
//		if (type == collider2->GetType())
//		{
//			return false;
//		}
//	}
//
//	for (int type : collider2->m_vNoCollideWith)
//	{
//		if (type == collider1->GetType())
//		{
//			return false;
//		}
//	}
//
//	return true;
//}

void PhysicManager::CheckCollision(std::vector<Collider*> collider)
{
	for (int i = 0; i < collider.size(); i++)
	{
		for (int j = i + 1; j < collider.size(); j++)
		{
			if (collider[i] == collider[j])
				continue;

			if (collider[i]->mIsActive == false || collider[j]->mIsActive == false)
				continue;

			/*if (CanCollideWith(collider[i], collider[j]) == false)
				continue;*/


			XMFLOAT3 pos1 = collider[i]->GetPosition();
			XMFLOAT3 pos2 = collider[j]->GetPosition();

			XMFLOAT3 dir = pos2 - pos1;
			float dist = sqrt((pos1.x - pos2.x) * (pos1.x - pos2.x) + (pos1.y - pos2.y) * (pos1.y - pos2.y) + (pos1.z - pos2.z) * (pos1.z - pos2.z));
			float minDist = collider[i]->GetRayon() + collider[j]->GetRayon();

			if (dist <= minDist)
			{
				collider[i]->m_fCollision(collider[i], collider[j]);
				collider[j]->m_fCollision(collider[j], collider[i]);

				float overlap = 0.5f * (minDist - dist);
				dir = dir / dist;

				pos1 -= dir * overlap;
				pos2 += dir * overlap;

				/*if (collider[i]->IsStatic() == false)
					collider[i]->SetPosition(pos1);

				if (collider[j]->IsStatic() == false)
					collider[j]->SetPosition(pos2);*/

				//rebond
				/*if (collider[i]->IsBounce() || collider[j]->IsBounce())
				{
					float restitution = 0.8f;

					XMFLOAT3 v1 = *collider[i]->GetVelocity();
					XMFLOAT3 v2 = *collider[j]->GetVelocity();

					XMFLOAT3 rv = v2 - v1;

					float temp = rv.x * dir.x + rv.y * dir.y + rv.z * dir.z;

					float cImpulse = -(1 + restitution) * temp / 2.0f;
					XMFLOAT3 impulse = dir * cImpulse;

					if (collider[i]->IsBounce())
						*collider[i]->GetVelocity() -= impulse;

					if (collider[j]->IsBounce())
						*collider[j]->GetVelocity() -= impulse;
				}*/
			}
		}
	}
}