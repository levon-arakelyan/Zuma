#ifndef __SEXY_CIRCLECOMMON_H__
#define __SEXY_CIRCLECOMMON_H__

#include <SexyAppFramework/Point.h>

// For convenience of making mods that want a different window size.
#define CIRCLE_WINDOW_WIDTH 640
#define CIRCLE_WINDOW_HEIGHT 480

#define MAX_PRIORITY 5
#define MAX_BALL_COLORS 6
#define MAX_GAP_SIZE 300

// From looking at SexyAppFramework code it seems like this specific PI constant was just copy-pasted everywhere.
// We need this specific one instead of SEXY_PI for accurate codegen.
#define SEXY_PI 3.1415901f

#ifdef CIRCLE_ENDIAN_SWAP_ENABLED
unsigned int ByteSwap(unsigned int theValue);
#endif

namespace Sexy
{
    class ButtonListener;
    class CheckboxListener;
    class CircleButton;
    class CircleCheckbox;
    class DialogButton;
    class Dialog;
    class EditWidget;
    class Graphics;
    class Image;
    class MemoryImage;
    class MTRand;
    class Widget;

    enum MirrorType
    {
        MirrorType_None,
        MirrorType_X,
        MirrorType_Y,
        MirrorType_XY,
    };

    enum PowerType
    {
        PowerType_Bomb,
        PowerType_SlowDown,
        PowerType_Accuracy,
        PowerType_MoveBackwards,
        PowerType_Max,
        PowerType_None = 4,
    };

    enum DialogType
    {
        DialogType_Options = 0,
        DialogType_ConfirmCheckForUpdates = 1,
        DialogType_Update = 2,
        DialogType_User = 7,
        DialogType_CreateUser = 8,
        DialogType_RenameUser = 9,
        DialogType_NameEntry = 10,
        DialogType_NameConflict = 11,
        DialogType_ConfirmDeleteUser = 12,
        DialogType_ConfirmContinue = 13,
        DialogType_Stats = 14,
        DialogType_GetReady = 15,
        DialogType_NextTemple = 16,
        DialogType_Register = 17,
        DialogType_RegisterError = 18,
        DialogType_AlreadyRegistered = 19,
        DialogType_ConfirmMainMenu = 20,
        DialogType_ConfirmQuit = 21,
        DialogType_NeedRegister = 22,
        DialogType_Modes = 23,
        DialogType_ColorsBan = 24,
        DialogType_Unpowered = 25,
        DialogType_Sonic = 26,
        DialogType_ModeHelp = 27,
        DialogType_MovingHole = 28,
        // 29 reserved (was MaxPower)
        DialogType_ChainCount = 30,
        DialogType_ColorShift = 31,
        DialogType_ColorShiftTarget = 32,
        DialogType_Invisible = 33,
        DialogType_KillerBall = 34,
        DialogType_ShootSpeed = 35,
        DialogType_MultiFrog = 36,
        DialogType_LevelSwap = 37,
        DialogType_MultiGame = 38,
        DialogType_LockedAim = 39,
        DialogType_MiniGame = 40,
        DialogType_Max,
    };

    typedef TPoint<int> IntPoint;

    extern MTRand gThreadRand;
    extern MTRand gAppRand;

    extern int gMainThreadId;

    extern const char *gSmallGauntletStages[];
    extern const char *gGauntletStages[];
    extern uint gTextBallColors[MAX_BALL_COLORS];
    extern uint gDarkBallColors[MAX_BALL_COLORS];
    extern uint gBrightBallColors[MAX_BALL_COLORS];
    extern uint gBallColors[MAX_BALL_COLORS];

    extern int gButtonSequenceCount;
    extern int gLastButtonOver;

    extern int gSaveGameVersion;

    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    std::string GetTimeString(int aTime);
    void SetupEditWidget(EditWidget *theWidget);
    int AppGetTickCount();
    int GetBoardStateCount();
    int AppRand();
    int ThreadRand();
    void LoadResourceGroup(const char *theGroup);
    void FreeResourceGroup(const char *theGroup);
    std::string GetSaveGameName(bool practice, int userId);

    void MirrorPoint(float &x, float &y, MirrorType theMirror);
    void MirrorPoint(int &x, int &y, MirrorType theMirror);
    void MirrorRect(int &x, int &y, int w, int h, MirrorType theMirror);
    void ImageMirror(MemoryImage *theImage, MirrorType theMirror);

    // Ball radius in use: 16 normally, smaller in Mini-Game mode. Whole pixels,
    // because chain spacing and collisions work in whole path points.
    const int kNormalBallRadius = 16;
    extern int gBallRadius;
    inline int GetDefaultBallRadius() { return gBallRadius; }
    inline float GetBallScale() { return (float)gBallRadius / (float)kNormalBallRadius; }

    // Normal-size balls while in scope (the help screen's layout is fixed).
    class NormalBallSizeScope
    {
        int mSavedRadius;

    public:
        NormalBallSizeScope() : mSavedRadius(gBallRadius) { gBallRadius = kNormalBallRadius; }
        ~NormalBallSizeScope() { gBallRadius = mSavedRadius; }
    };

    void DrawCheckboxText(Graphics *g, std::string const &theText, Widget *theWidget);
    void SetupButton(DialogButton *theButton, int numCols);
    CircleButton *MakeButton(int id, ButtonListener *theListener, std::string const &label, int flags, Image *image, int numCols);
    CircleCheckbox *MakeCheckbox(int id, CheckboxListener *theListener);
    void SetupDialog(Dialog *theDialog, int theMinWidth);
    void SetupEditWidget(EditWidget *theWidget);
    MemoryImage *CutoutImageFromAlpha(MemoryImage *theBackgroundImage, MemoryImage *theAlpha, int x, int y);
    void FillCircle(Graphics *g, int x, int y, int theRadius);
    // Color shift custom mapping must be one-to-one (colors that don't shift
    // stay themselves), so two colors never turn into the same one. Returns
    // false and resets to the default mapping when it is not.
    bool NormalizeColorShiftMap(int theMap[MAX_BALL_COLORS], bool theEnabled[MAX_BALL_COLORS]);
    int BoardGetTickCount();
};

extern int gLastTypeFrame;

#endif
