#include "pch.h"
#include "ParamSetting.h"

int ParamSetting::GameRows = 8;
int ParamSetting::GameCols = 10;
int ParamSetting::PicNum = 20;
int ParamSetting::ThemeIndex = 0;
BOOL ParamSetting::BgmOpen = TRUE;

CString ParamSetting::MainBgPath = L".\\res\\bg_main.bmp";
CString ParamSetting::BasicBgPath = L".\\res\\bg_basic.bmp";
CString ParamSetting::RelaxBgPath = L".\\res\\bg_relax.bmp";
CString ParamSetting::LevelBgPath = L".\\res\\bg_level.bmp";
CString ParamSetting::ElementPath = L".\\res\\element.bmp";
CString ParamSetting::MaskPath = L".\\res\\mask.bmp";
CString ParamSetting::BgmPath = L".\\res\\bgm.mp3";
CString ParamSetting::ClickSoundPath = L".\\res\\fruit_click.wav";
CString ParamSetting::ClearSoundPath = L".\\res\\fruit_clear.wav";

void ParamSetting::ApplyTheme(int themeIndex)
{
    ThemeIndex = themeIndex;

    switch (themeIndex)
    {
    case 0:
        ElementPath = L".\\res\\element.bmp";
        MaskPath = L".\\res\\mask.bmp";
        break;
    case 1:
        ElementPath = L".\\res\\element_theme2.bmp";
        MaskPath = L".\\res\\mask_theme2.bmp";
        break;
    default:
        ElementPath = L".\\res\\element.bmp";
        MaskPath = L".\\res\\mask.bmp";
        break;
    }
}
