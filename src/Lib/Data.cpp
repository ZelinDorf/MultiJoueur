#include "pch.h"
#include "Data.h"

void Data::Init(Cmd cmd, std::vector<void*> data, std::vector<Type> type)
{
	mCmd = cmd;
	m_vType = type;

	int currentData = 0;

	int buf_len = 1;
	char* buf = nullptr;

	for (size_t i = 0; i < data.size(); i++)
	{
		switch (m_vType[currentData])
		{
		case TYPE_INT1:
			buf_len += 1;
			break;
		case TYPE_INT4:
			buf_len += 4;
			break;
		case TYPE_XMFLOAT3:
			buf_len += 12;
			break;
		case TYPE_XMFLOAT4:
			buf_len += 16;
			break;
		case TYPE_BOOL:
			buf_len += 1;
			break;
		case TYPE_FLOAT:
			buf_len += 4;
			break;
		case TYPE_PTR:
			buf_len += 4;
			break;
		default:
			break;
		}
		currentData++;
	}

	buf = new char[buf_len];
	int offset = 1;

	for (size_t i = 0; i < currentData; i++)
	{
		switch (m_vType[i])
		{
		case TYPE_INT1:
			memcpy(buf + offset, data[i], 1);
			offset += 1;
			break;
		case TYPE_INT4:
			memcpy(buf + offset, data[i], 4);
			offset += 4;
			break;
		case TYPE_XMFLOAT3:
			memcpy(buf + offset, data[i], 12);
			offset += 12;
			break;
		case TYPE_XMFLOAT4:
			memcpy(buf + offset, data[i], 16);
			offset += 16;
			break;
		case TYPE_BOOL:
			memcpy(buf + offset, data[i], 1);
			offset += 1;
			break;
		case TYPE_FLOAT:
			memcpy(buf + offset, data[i], 4);
			offset += 4;
			break;
		default:
			break;
		}
	}	

	int cmd8 = cmd;

	memcpy(buf, &cmd8, 1);

	mByte = buf;

	mSize = buf_len;
}