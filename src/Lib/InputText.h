#ifndef INPUTTEXT_H_DEFINED
#define INPUTTEXT_H_DEFINED

#include "pch.h"

class InputText
{
public:
    InputText();

    void Create(int _size, XMFLOAT3 _color = CPU_WHITE);

    void HandleInput(bool _onlyNb = false);
    void Render();
    void Reset();

    bool IsActive() const { return mIsActive; }
    void SetActive(bool _state) { mIsActive = _state; }
    bool IsFinished() const { return mFinished; }

    const std::string& GetInitText() const { return mText; }
    const std::string GetText();
    void SetText(const std::string& _text) { mText = _text; mInitTextSize = mText.size(); }

    void SetPos(XMINT2 _pos) { mPos = _pos; }
    XMINT2 GetPos() const { return mPos; }

    void SetAnchor(int _anchor) { mAnchor = _anchor; }


private:
    int mAnchor = 0;
    bool mIsActive = false;
    XMINT2 mPos = { 0, 0 };
    cpu_font mFont;
    std::string mText;
    int mInitTextSize = 0;
    bool mFinished = false;
};
#endif