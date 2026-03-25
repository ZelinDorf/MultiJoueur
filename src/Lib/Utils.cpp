#include "pch.h"
#include "Utils.h"

#include <stdlib.h>

int Convert::ConvertToInt1(const char* data)
{
	int var = 0;
	memcpy(&var, data, 1);
	return var;
}

int Convert::ConvertToInt4(const char* data)
{
	int var = 0;
	memcpy(&var, data, 4);
	return var;
}

float Convert::ConvertToFloat(const char* data)
{
	float var = 0.0f;
	memcpy(&var, data, 4);
	return var;
}

bool Convert::ConvertToBool(const char* data)
{
	bool var = true;
	memcpy(&var, data, 1);
	return var;
}

XMFLOAT3 Convert::ConvertToXMFLOAT3(const char* data)
{
	int offset = 0;

	XMFLOAT3 var = { 0.f, 0.f, 0.f };

	memcpy(&var, data, 12);

	return var;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

char* Convert::int1ToByte(int convert)
{
	const int var_len = 1;
	char* buf[var_len];

	memcpy(buf, &convert, var_len);

	return buf[0];
}

char* Convert::int4ToByte(int convert)
{
	const int var_len = 4;
	char* buf[var_len];

	memcpy(buf, &convert, var_len);

	return buf[0];
}

char* Convert::floatToByte(float convert)
{
	const int var_len = 4;
	char* buf[var_len];

	memcpy(buf, &convert, var_len);

	return buf[0];
}

char* Convert::boolToByte(bool convert)
{
	const int var_len = 1;
	char* buf[var_len];

	memcpy(buf, &convert, var_len);

	return buf[0];
}

char* Convert::XMFLOAT3ToByte(XMFLOAT3 convert)
{
	const int var_len = 12;
	char* buf[var_len];

	memcpy(buf, &convert, var_len);

	return buf[0];
}

bool Convert::WorldToScreenPos(XMFLOAT3 worldPos, XMFLOAT4X4 view, XMFLOAT4X4 proj, int windowWidth, int windowHeight, XMFLOAT2& screenPos)
{
	float viewportX = 0.f;
	float viewportY = 0.f;
	float viewportWidth = windowWidth;
	float viewportHeight = windowHeight;
	float minZ = 0.f;
	float maxZ = 1.f;

	XMVECTOR pos = XMLoadFloat3(&worldPos);

	XMMATRIX matProj = XMLoadFloat4x4(&proj);

	XMMATRIX matView = XMLoadFloat4x4(&view);

	XMVECTOR projected = XMVector3Project(
		pos,
		viewportX, viewportY,
		viewportWidth, viewportHeight,
		minZ, maxZ,
		matProj,
		matView,
		XMMatrixIdentity() // world
	);

	XMFLOAT3 screen;
	XMStoreFloat3(&screen, projected);

	// Derrière la caméra
	if (screen.z < 0.0f || screen.z > 1.0f)
		return false;

	screenPos.x = screen.x;
	screenPos.y = screen.y;

	return true;
}
