#pragma once

class Collider;

class PhysicManager
{
private:
	bool CanCollideWith(Collider* collider1, Collider* collider2);

public:
	void CheckCollision(std::vector<Collider*> entity);
};