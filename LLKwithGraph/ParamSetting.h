#pragma once
#include <afxstr.h>

class ParamSetting
{
public:
    static int GameRows;
    static int GameCols;
    static int PicNum;
    static int ThemeIndex;
    static BOOL BgmOpen;

    static CString MainBgPath;
    static CString BasicBgPath;
    static CString RelaxBgPath;
    static CString LevelBgPath;
    static CString ElementPath;
    static CString MaskPath;
    static CString BgmPath;
    static CString ClickSoundPath;
    static CString ClearSoundPath;

public:
    static void ApplyTheme(int themeIndex);
};
