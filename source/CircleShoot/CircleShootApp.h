#ifndef __CIRCLESHOOTAPP_H__
#define __CIRCLESHOOTAPP_H__

#include <SexyAppFramework/SexyAppBase.h>
#include "CircleCommon.h"

namespace Sexy
{
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    class WidgetMover;
    class Widget;
    class Board;
    class WorkerThread;
    class LevelParser;
    class LoadingScreen;
    class MainMenu;
    class AdventureScreen;
    class PracticeScreen;
    class CreditsScreen;
    class HelpScreen;
    class MoreGamesScreen;
    class ProfileMgr;
    class HighScoreMgr;
    class UserProfile;
    class Buffer;

    class CircleShootApp : public SexyAppBase
    {
    public:
        WidgetMover *mWidgetMover;
        Board *mBoard;
        MainMenu *mMainMenu;
        PracticeScreen *mPracticeScreen;
        AdventureScreen *mAdventureScreen;
        HelpScreen *mHelpScreen;
        MoreGamesScreen *mMoreGamesScreen;
        LoadingScreen *mLoadingScreen;
        CreditsScreen *mCreditsScreen;
        WorkerThread *mWorkerThread;
        LevelParser *mLevelParser;
        ProfileMgr *mProfileMgr;
        HighScoreMgr *mHighScoreMgr;
        UserProfile *mProfile;
        Buffer mSaveGameBuffer;
        bool mDidNextTempleDialog;
        int mSongId;
        int mLastSong;
        int mLastSongSwitchTime;
        int mUnk28;
        int mUnk29;
        bool mDoPlayCount;
        int mPlayCount;
        int mMaxExecutions;
        int mMaxPlays;
        int mMaxTime;
        bool mIsPractice;
        int mUnk36;
        bool mColorsBanMode;
        bool mBannedColors[MAX_BALL_COLORS];
        bool mUnpoweredMode;
        bool mDisabledPowerUps[PowerType_Max];
        bool mNoSwapMode;
        bool mSonicMode;
        bool mMachineGunMode;
        bool mUglyChainMode;
        bool mMovingHoleMode;
        float mChainSpeedMultiplier;
        int mMovingHoleSpeed; // 0 = Steady, 100 = Ultra fast
        // Append new mode fields at the end so existing member offsets stay stable
        // across incremental MSVC builds (shifting mid-class fields caused quit ODR crashes).
        bool mCombolessMode;
        bool mGapFreeMode;
        bool mChainCountMode;
        int mChainBonusThreshold; // 1-20 clears before chain bonus
        bool mChainBonusDisabled;
        bool mBankruptMode;
        bool mColorShiftMode;
        float mColorShiftHz; // seconds between color shifts (1-10, step 0.25)
        int mColorShiftMap[MAX_BALL_COLORS];
        bool mColorShiftRandom;
        bool mColorShiftEnabled[MAX_BALL_COLORS];
        bool mInvisibleMode;
        float mInvisibleDurationSec; // how long balls stay invisible
        float mInvisibleIntervalSec; // how often a new invisibility wave starts
        int mInvisiblePercent;       // 4-100, step 2: share of chain balls per wave
        bool mColorsBanRandom;       // pick random banned colors each round
        int mColorsBanRandomCount;   // 1-5 colors banned when random is on
        bool mActiveBannedColors[MAX_BALL_COLORS]; // effective bans for current round
        bool mBaseMinimumMode;   // minimal geometric visuals
        bool mAutoAdvanceMode;   // skip level begin/end/lose transition delays
        bool mKillerBallMode;
        float mKillerBallIntervalSec; // seconds between killer launches
        float mKillerBallFlightSec;   // seconds for killer to reach the frog
        bool mLightSpeedMode; // frog shots reach destination instantly
        bool mShootSpeedMode;
        float mShootSpeedMultiplier; // 0.1x-5x when shoot speed is on and not instant
        bool mShootSpeedInstant;     // mutually exclusive with the multiplier
        bool mMultiFrogMode;         // extra frogs equally spaced around the gun
        int mMultiFrogCount;         // 1-4 frogs when multi-frog is on
        bool mNonStopMode;           // hole-side chain segments keep rolling across gaps
        bool mLevelSwapMode;
        bool mMissileStrikeMode;            // aim button fires a big bomb shot
        bool mMultiGameMode;         // several copies of the level played at once
        int mMultiGameCount;         // 1-4 copies when multi game is on
        bool mMuteGameSfx;           // set while a background Multi game copy updates
        int mLevelSwapIntervalSec;   // 1-60: seconds between board swaps
        bool mLockedAimMode;         // frog only turns to fixed positions (Q/E)
        int mLockedAimCount;         // 1-6 evenly spaced positions, first one up
        bool mMiniGameMode;          // smaller balls
        int mMiniGamePercent;        // 50-100, step 10: ball size

        bool IsColorBanned(int theColor) const;
        void RollRandomBannedColors(int theNumColors = -1);
        bool IsPowerUpDisabled(int thePowerType) const;
        float GetChainSpeedMultiplier() const;

        CircleShootApp();
        virtual ~CircleShootApp();

        virtual void Init();
        virtual void Shutdown();
        virtual void UpdateFrames();
        virtual void ButtonDepress(int theId);

        virtual Dialog *NewDialog(int theDialogId, bool isModal, const SexyString &theDialogHeader, const SexyString &theDialogLines, const SexyString &theDialogFooter, int theButtonMode);
        virtual bool KillDialog(int theDialogId);
        // Silenced while a background Multi game copy is being updated.
        virtual void PlaySample(int theSoundNum);
        virtual void PlaySample(int theSoundNum, int thePan);

        virtual void GotFocus();
        virtual void LostFocus();

        Board *GetBoard() { return mBoard; }

        void MakeBoard();
        void CleanupWidgets();
        void ShowLoadingScreen();
        void ShowHelpScreen();
        void StartAdventureGame(int theStage);
        void StartPracticeGame(const std::string &theLevelName, int theStartLevel, bool endless);

        bool CheckSaveGame(bool showConfirm);
        void StartSavedGame(bool showConfirm);

        void SaveProfile();
        void LoadingThreadProc();
        void LoadingThreadCompleted();

        void SwitchSong(int id);
        void PlaySong(int id, bool fade, double fadeSpeed);

        void DoCheckForUpdatesDialog();
        void DoUserDialog();
        void DoConfirmQuitDialog();
        void DoCreateUserDialog();
        void DoRenameUserDialog(const std::string &theName);
        void DoConfirmDeleteUserDialog(const std::string &theName);
        void DoRegisterDialog();
        void DoNextTempleDialog();
        void DoOptionsDialog();
        void DoModesDialog();
        void DoColorsBanDialog();
        void DoUnpoweredDialog();
        void DoSonicDialog();
        void DoMovingHoleDialog();
        void DoChainCountDialog();
        void DoColorShiftDialog();
        void DoColorShiftTargetDialog(int theSrcColor, int initialDest);
        void DoInvisibleDialog();
        void DoKillerBallDialog();
        void DoShootSpeedDialog();
        void DoMultiFrogDialog();
        void DoLevelSwapDialog();
        void DoMultiGameDialog();
        void DoLockedAimDialog();
        void DoMiniGameDialog();
        void DoModeHelpDialog(const std::string &theTitle, const std::string &theDescription);
        void DoConfirmContinueDialog(const std::string &theVerboseLevelString, const std::string &theDisplayName, int theScore);
        void DoGetReadyDialog();
        void DoConfirmMainMenuDialog();
        void DoStatsDialog(bool slide, bool doCounter);

        void FinishUpdateDialogs(int theDialogId, bool confirm);
        void FinishUserDialog(bool confirm);
        void FinishConfirmQuitDialog(bool confirm);
        void FinishCreateUserDialog(bool confirm);
        void FinishRenameUserDialog(bool confirm);
        void FinishConfirmDeleteUserDialog(bool confirm);
        void FinishNeedRegisterDialog(bool confirm);
        void FinishRegisterDialog(bool confirm);
        void FinishNextTempleDialog(bool save);
        void FinishConfirmContinueDialog(bool startGame);
        void FinishConfirmContinueDialogCancel();
        void FinishGetReadyDialog();
        void FinishOptionsDialog(bool confirm);
        void FinishModesDialog(bool apply);
        void SaveModesToRegistry();
        void LoadModesFromRegistry();
        void FinishColorsBanDialog(bool apply);
        void FinishUnpoweredDialog(bool apply);
        void FinishSonicDialog(bool apply);
        void FinishMovingHoleDialog(bool apply);
        void FinishChainCountDialog(bool apply);
        void FinishColorShiftDialog(bool apply);
        void FinishColorShiftTargetDialog(bool apply);
        void FinishInvisibleDialog(bool apply);
        void FinishKillerBallDialog(bool apply);
        void FinishShootSpeedDialog(bool apply);
        void FinishMultiFrogDialog(bool apply);
        void FinishLevelSwapDialog(bool apply);
        void FinishMultiGameDialog(bool apply);
        void FinishLockedAimDialog(bool apply);
        void FinishMiniGameDialog(bool apply);
        void FinishConfirmMainMenuDialog(bool mainMenu);
        void FinishStatsDialog(bool);

        bool CheckYesNoButton(int theButton);

        void ShowMainMenu();
        void ShowAdventureScreen(bool fromMenu, bool revealTemple);
        void ShowPracticeScreen(bool fromMenu);
        void ShowCreditsScreen(bool happyEnd);
        void ShowMoreGamesScreen();

        void EndHelpScreen();
        void ReturnToMainMenu();
    };

};

static inline Sexy::CircleShootApp *GetCircleShootApp() { return (Sexy::CircleShootApp *)Sexy::gSexyAppBase; }

#endif
