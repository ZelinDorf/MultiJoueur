#include "pch.h"
#ifndef INPUTTEXT_CPP_DEFINED
#define INPUTTEXT_CPP_DEFINED

#include "InputText.h"

InputText::InputText()
{

}

void InputText::Create(int _size, XMFLOAT3 _color)
{
    mFont.Create(_size, _color);
}

void InputText::HandleInput(bool _onlyNb)
{
    if (mFinished)
        return;

    if(!_onlyNb)
    {
        // Lettres A-Z + minuscules avec Shift
        for (char c = 'A'; c <= 'Z'; c++)
        {
            if (cpuInput.IsKeyDown(c))
            {
                if (cpuInput.IsKey(VK_SHIFT))
                    mText += c;
                else
                    mText += (c + 32); // minuscule
            }
        }

        // Espace 
        if (cpuInput.IsKeyDown(VK_SPACE))
            mText += ' ';

        
    }

    // Chiffres
    for (char c = '0'; c <= '9'; c++)
    {
        if (cpuInput.IsKeyDown(c))
            mText += c;
    }

    // Point
    if (cpuInput.IsKeyDown(VK_OEM_PERIOD) || cpuInput.IsKeyDown(VK_DECIMAL))
        mText += '.';

    // Pav� num�rique
    int temp = 0;
    for (int i = VK_NUMPAD0; i <= VK_NUMPAD9; i++)
    {
        if (cpuInput.IsKeyDown(i))
            mText += std::to_string(temp);
        temp++;
    }

    // Backspace
    if (cpuInput.IsKeyDown(VK_BACK))
    {
        if (!mText.empty())
            mText.pop_back();
    }

    // Validation
    if (cpuInput.IsKeyDown(VK_RETURN))
        mFinished = true;
}

void InputText::Render()
{
    cpuDevice.DrawText(&mFont,
        mText.c_str(),
        mPos.x, mPos.y,
        mAnchor);
}

void InputText::Reset()
{
    mText.clear();
    mFinished = false;
}

const std::string InputText::GetText()
{
    int newSize = mText.size() - mInitTextSize;

    return mText.substr(mInitTextSize, newSize);
}

#endif