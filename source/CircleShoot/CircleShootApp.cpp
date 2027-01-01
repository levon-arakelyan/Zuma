#include "Zuma_Prefix.pch"

#include <SexyAppFramework/MTRand.h>
#include <SexyAppFramework/MusicInterface.h>
#include <SexyAppFramework/ResourceManager.h>
#include <SexyAppFramework/MemoryImage.h>
#include <SexyAppFramework/Dialog.h>
#include <SexyAppFramework/Font.h>
#include <SexyAppFramework/ImageFont.h>
#include <SexyAppFramework/WidgetManager.h>
#include <SexyAppFramework/Checkbox.h>
#include <SexyAppFramework/DialogButton.h>

#include "Board.h"
#include "DataSync.h"
#include "CircleCommon.h"
#include "CircleShootApp.h"
#include "LoadingScreen.h"
#include "MainMenu.h"
#include "CreateUserDialog.h"
#include "OptionsDialog.h"
#include "ModesDialog.h"
#include "ColorsBanDialog.h"
#include "UnpoweredDialog.h"
#include "SonicDialog.h"
#include "MovingHoleDialog.h"
#include "ChainCountDialog.h"
#include "ColorShiftDialog.h"
#include "ColorShiftTargetDialog.h"
#include "InvisibleDialog.h"
#include "KillerBallDialog.h"
#include "ShootSpeedDialog.h"
#include "MultiFrogDialog.h"
#include "MultiGameDialog.h"
#include "LockedAimDialog.h"
#include "MiniGameDialog.h"
#include "ModeDefaults.h"
#include "ModInfo.h"
#include "LevelSwapDialog.h"
#include "ConfirmContinueDialog.h"
#include "StatsDialog.h"
#include "UserDialog.h"
#include "AdventureScreen.h"
#include "PracticeScreen.h"
#include "MoreGamesScreen.h"
#include "CreditsScreen.h"
#include "HelpScreen.h"
#include "LevelParser.h"
#include "ProfileMgr.h"
#include "HighScoreMgr.h"
#include "WidgetMover.h"
#include "WorkerThread.h"
#include "Res.h"

using namespace Sexy;

CircleShootApp::CircleShootApp()
{
    mTitle = std::string(ModInfo::kModName) + " v" + ModInfo::kModVersion;
    mRegKey = ModInfo::kRegKey;

    mAutoEnable3D = true;

    mLevelParser = new LevelParser();
    mProfileMgr = new ProfileMgr();
    mHighScoreMgr = new HighScoreMgr();
    mWidgetMover = new WidgetMover();
    mWorkerThread = new WorkerThread();

    mWidth = CIRCLE_WINDOW_WIDTH;
    mHeight = CIRCLE_WINDOW_HEIGHT;

    mAdventureScreen = NULL;
    mBoard = NULL;
    mMainMenu = NULL;
    mPracticeScreen = NULL;
    mProfile = NULL;
    mHelpScreen = NULL;
    mMoreGamesScreen = NULL;
    mLoadingScreen = NULL;
    mCreditsScreen = NULL;

    mSongId = 0;
    mLastSong = -1;
    mUnk28 = 0;
    mMusicVolume = 0.6;
    mSfxVolume = 0.6;
    mDoPlayCount = false;
    mPlayCount = 0;
    mUnk29 = 0;
    mMaxExecutions = 0;
    mMaxPlays = 0;
    mMaxTime = 0;
    mColorsBanMode = false;
    mColorsBanRandom = ModeDefaults::kColorsBanRandom;
    mColorsBanRandomCount = ModeDefaults::kColorsBanRandomCount;
    for (int i = 0; i < MAX_BALL_COLORS; i++)
    {
        mBannedColors[i] = ModeDefaults::kBannedColor;
        mActiveBannedColors[i] = false;
    }
    mUnpoweredMode = false;
    for (int i = 0; i < PowerType_Max; i++)
        mDisabledPowerUps[i] = ModeDefaults::kDisabledPowerUp;
    mNoSwapMode = false;
    mSonicMode = false;
    mMachineGunMode = false;
    mUglyChainMode = false;
    mMovingHoleMode = false;
    mChainSpeedMultiplier = ModeDefaults::kChainSpeedMultiplier;
    mMovingHoleSpeed = ModeDefaults::kMovingHoleSpeed; // ~old 0.5s crawl rate; 100 = Ultra fast (~0.1s)
    mCombolessMode = false;
    mGapFreeMode = false;
    mChainCountMode = false;
    mChainBonusThreshold = ModeDefaults::kChainBonusThreshold; // the normal game starts the chain bonus at 5 clears
    mChainBonusDisabled = ModeDefaults::kChainBonusDisabled;
    mBankruptMode = false;
    mColorShiftMode = false;
    mColorShiftHz = ModeDefaults::kColorShiftSec;
    for (int i = 0; i < MAX_BALL_COLORS; i++)
    {
        mColorShiftMap[i] = (i + 1) % MAX_BALL_COLORS;
        mColorShiftEnabled[i] = ModeDefaults::kColorShiftEnabled;
    }
    mColorShiftRandom = ModeDefaults::kColorShiftRandom;
    mInvisibleMode = false;
    mInvisibleDurationSec = ModeDefaults::kInvisibleDurationSec;
    mInvisibleIntervalSec = ModeDefaults::kInvisibleIntervalSec;
    mInvisiblePercent = ModeDefaults::kInvisiblePercent;
    mBaseMinimumMode = false;
    mAutoAdvanceMode = false;
    mKillerBallMode = false;
    mKillerBallIntervalSec = ModeDefaults::kKillerBallIntervalSec;
    mKillerBallFlightSec = ModeDefaults::kKillerBallFlightSec;
    mLightSpeedMode = false;
    mShootSpeedMode = false;
    mShootSpeedMultiplier = ModeDefaults::kShootSpeedMultiplier;
    mShootSpeedInstant = ModeDefaults::kShootSpeedInstant;
    mMultiFrogMode = false;
    mMultiFrogCount = ModeDefaults::kMultiFrogCount;
    mNonStopMode = false;
    mLevelSwapMode = false;
    mMissileStrikeMode = false;
    mMultiGameMode = false;
    mMultiGameCount = ModeDefaults::kMultiGameCount;
    mMuteGameSfx = false;
    mLevelSwapIntervalSec = ModeDefaults::kLevelSwapIntervalSec;
    mLockedAimMode = false;
    mLockedAimCount = ModeDefaults::kLockedAimCount;
    mMiniGameMode = false;
    mMiniGamePercent = ModeDefaults::kMiniGamePercent;
}

CircleShootApp::~CircleShootApp()
{
    // Sexy::SpriteMgrDeleteGlobals()
    // Sexy::BallDeleteGlobals()
    // Sexy::GunDeleteGlobals()

    delete mLevelParser;
    delete mProfileMgr;
    delete mHighScoreMgr;
    delete mWidgetMover;
    delete mWorkerThread;

    // mResourceManager->DeleteResources("");
}

// First launch of the mod: start from the original game's settings (volume,
// screen mode, last player, saved modes) so nothing has to be set up again.
// Does nothing once the mod has its own settings.
static void CopyOriginalSettingsOnce()
{
    std::string aModKey = std::string("SOFTWARE\\") + ModInfo::kRegKey;
    HKEY aKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, aModKey.c_str(), 0, KEY_READ, &aKey) == ERROR_SUCCESS)
    {
        RegCloseKey(aKey);
        return;
    }

    std::string anOrigKey = std::string("SOFTWARE\\") + ModInfo::kOriginalRegKey;
    HKEY aSrc;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, anOrigKey.c_str(), 0, KEY_READ, &aSrc) != ERROR_SUCCESS)
        return;

    HKEY aDest;
    DWORD aDisp;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, aModKey.c_str(), 0, NULL, REG_OPTION_NON_VOLATILE,
                        KEY_ALL_ACCESS, NULL, &aDest, &aDisp) == ERROR_SUCCESS)
    {
        // SHCopyKey copies the values and subkeys (shlwapi, loaded on demand).
        typedef LONG(WINAPI * SHCopyKeyFunc)(HKEY, LPCSTR, HKEY, DWORD);
        HMODULE aLib = LoadLibraryA("shlwapi.dll");
        if (aLib != NULL)
        {
            SHCopyKeyFunc aCopy = (SHCopyKeyFunc)GetProcAddress(aLib, "SHCopyKeyA");
            if (aCopy != NULL)
                aCopy(aSrc, NULL, aDest, 0);
            FreeLibrary(aLib);
        }
        RegCloseKey(aDest);
    }
    RegCloseKey(aSrc);
}

void CircleShootApp::Init()
{
    CopyOriginalSettingsOnce();
    SexyAppBase::Init();

    mMaxExecutions = GetInteger("MaxExecutions", 0);
    mMaxPlays = GetInteger("MaxPlays", 0);
    mMaxTime = GetInteger("MaxTime", 60);

#ifdef _WIN32
    mLastSongSwitchTime = GetTickCount() - 100000;
    gMainThreadId = (int)GetCurrentThreadId();
#else
#ifdef _POSIX
    // todo
    gMainThreadId = (int)pthread_self();
#endif
#error Unimplemented on this platform.
#endif

    gThreadRand.SRand(Sexy::Rand());
    gAppRand.SRand(Sexy::Rand());

    // Restore the modes chosen in the previous session (needs gAppRand for
    // random banned colors).
    LoadModesFromRegistry();

    this->mProfileMgr->Load();
    this->mHighScoreMgr->Load();

    std::string profile;

    if (this->RegistryReadString("CurUser", &profile))
    {
        mProfile = mProfileMgr->GetProfile(profile);
    }
    else
    {
        mProfile = mProfileMgr->GetAnyProfile();
    }

    if (!mLevelParser->ParseLevelFile("levels\\levels.xml"))
    {
        Popup(mLevelParser->GetErrorText());
        exit(0);
    }

    if (mLevelParser->mLevels.size() == 0)
    {
        Popup("No levels defined in levels.xml");
        exit(0);
    }

    // mResourceManager->SetAllowMissingProgramImages(true); // hack?

    LoadResourceManifest();
    if (!mResourceManager->LoadResources("Init"))
    {
        ShowResourceError(true);
    }

    ImageFont *fontMain10 = reinterpret_cast<ImageFont *>(mResourceManager->GetFont("FONT_MAIN10"));
    if (fontMain10)
    {
        ImageFont *fontDialog = reinterpret_cast<ImageFont *>(fontMain10->Duplicate());
        fontDialog->AddTag("Shadow1");
        mResourceManager->ReplaceFont("FONT_DIALOG", fontDialog);

        ImageFont *fontMain10Outline = reinterpret_cast<ImageFont *>(fontMain10->Duplicate());
        fontMain10Outline->RemoveTag("Outline");
        mResourceManager->ReplaceFont("FONT_MAIN10OUTLINE", fontDialog);

        ImageFont *fontMain10Outline2 = reinterpret_cast<ImageFont *>(fontMain10->Duplicate());
        fontMain10Outline2->RemoveTag("Outline2");
        mResourceManager->ReplaceFont("FONT_MAIN10OUTLINE2", fontDialog);

        ImageFont *fontMain10Outline3 = reinterpret_cast<ImageFont *>(fontMain10->Duplicate());
        fontMain10Outline3->RemoveTag("Outline3");
        mResourceManager->ReplaceFont("FONT_MAIN10OUTLINE3", fontDialog);
    }

    if (!ExtractInitResources(mResourceManager))
    {
        ShowResourceError(true);
    }

    SetCursorImage(0, Sexy::IMAGE_CURSOR_POINTER);
    SetCursorImage(1, Sexy::IMAGE_CURSOR_HAND);
    SetCursorImage(2, Sexy::IMAGE_CURSOR_DRAGGING);
    SetCursorImage(3, Sexy::IMAGE_CURSOR_TEXT);

    mMusicInterface->LoadMusic(0, "music\\zuma.mo3");
    mMusicInterface->LoadMusic(1, "music\\zuma.mo3");
    PlaySong(24, false, 0.01);
    ShowLoadingScreen();
}

void CircleShootApp::Shutdown()
{
    if (!this->mShutdown)
    {
        CleanupWidgets();

        if (this->mMaxTime <= 0)
        {
            if (this->mMaxPlays > 0)
            {
                // todo
            }
        }
        else
        {
            // todo
        }

        SexyAppBase::Shutdown();
    }
}

void CircleShootApp::UpdateFrames()
{
    SexyAppBase::UpdateFrames();
    mWidgetMover->Update();
}

void CircleShootApp::ButtonDepress(int theId)
{
    CheckYesNoButton(theId);
}

Dialog *CircleShootApp::NewDialog(int theDialogId,
                                  bool isModal,
                                  const SexyString &theDialogHeader,
                                  const SexyString &theDialogLines,
                                  const SexyString &theDialogFooter,
                                  int theButtonMode)
{
    CircleDialog *aDialog = new CircleDialog(Sexy::IMAGE_DIALOG_BACK,
                                             Sexy::IMAGE_DIALOG_BUTTON,
                                             theDialogId,
                                             isModal,
                                             theDialogHeader,
                                             theDialogLines,
                                             theDialogFooter,
                                             theButtonMode,
                                             false);

    Sexy::SetupDialog(aDialog, 348);
    return aDialog;
}

bool CircleShootApp::KillDialog(int theDialogId)
{
    Widget *aDialog = GetDialog(theDialogId);
    if (aDialog)
    {
        mWidgetMover->RemoveWidget(aDialog);
    }

    if (!SexyAppBase::KillDialog(theDialogId))
    {
        return false;
    }

    if (mDialogMap.empty())
    {
        if (mBoard != NULL)
            mWidgetManager->SetFocus(mBoard);
        else if (mMainMenu != NULL)
            mWidgetManager->SetFocus(mMainMenu);
    }

    return true;
}

void CircleShootApp::GotFocus()
{
    if (mBoard)
    {
        mBoard->Pause(false);
    }
}

void CircleShootApp::LostFocus()
{
    if (mBoard)
    {
        mBoard->Pause(true);
    }
}

void CircleShootApp::MakeBoard()
{
    mDidNextTempleDialog = false;
    CleanupWidgets();

    mBoard = new Board(this);

    mBoard->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mBoard);
    mWidgetManager->SetFocus(mBoard);
    mDoPlayCount = false;
}

void CircleShootApp::CleanupWidgets()
{
    if (mAdventureScreen)
    {
        mWidgetMover->SafeDeleteWidget(mAdventureScreen);
        mAdventureScreen = NULL;
    }

    if (mBoard)
    {
        if (mDoPlayCount)
        {
            mPlayCount++;
            mDoPlayCount = false;
        }

        mBoard->WaitForLoadingThread();
        if (mBoard->NeedSaveGame())
        {
            mBoard->SaveGame(GetSaveGameName(mBoard->IsPracticeMode(), mProfile->mId));
        }

        mWidgetMover->SafeDeleteWidget(mBoard);
        mBoard = NULL;
    }

    if (mLoadingScreen)
    {
        mWidgetMover->SafeDeleteWidget(mLoadingScreen);
        mLoadingScreen = NULL;
    }

    if (mMainMenu)
    {
        mWidgetMover->SafeDeleteWidget(mMainMenu);
        mMainMenu = NULL;
    }

    if (mPracticeScreen)
    {
        mWidgetMover->SafeDeleteWidget(mPracticeScreen);
        mPracticeScreen = NULL;
    }

    if (mMoreGamesScreen)
    {
        mWidgetMover->SafeDeleteWidget(mMoreGamesScreen);
        mMoreGamesScreen = NULL;
    }

    if (mHelpScreen)
    {
        mWidgetMover->SafeDeleteWidget(mHelpScreen);
        mHelpScreen = NULL;
    }

    if (mCreditsScreen)
    {
        mWidgetMover->SafeDeleteWidget(mCreditsScreen);
        mCreditsScreen = NULL;
    }
}

void CircleShootApp::ShowLoadingScreen()
{
    CleanupWidgets();

    mLoadingScreen = new LoadingScreen();

    mLoadingScreen->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mLoadingScreen);
    mWidgetManager->SetFocus(mLoadingScreen);
}

void CircleShootApp::ShowHelpScreen()
{
    mHelpScreen = new HelpScreen();
    mHelpScreen->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mHelpScreen);
    mWidgetManager->SetFocus(mHelpScreen);
    if (mBoard)
    {
        mBoard->Pause(true, true);
    }
    ClearUpdateBacklog();
}

void CircleShootApp::StartAdventureGame(int theStage)
{
    if (mDidNextTempleDialog && theStage == mProfile->mMaxStage && CheckSaveGame(false))
    {
        StartSavedGame(true);
    }
    else
    {
        MakeBoard();
        mBoard->SetStartLevel(mLevelParser->GetLevelNumByStage(theStage));
        mBoard->Reset(true);
        if (mProfile->mShowHelpScreen)
        {
            ShowHelpScreen();
        }

        PlaySong(0, 1, 0.01);
    }
}

void CircleShootApp::StartPracticeGame(const std::string &theLevelName, int theStartLevel, bool endless)
{
    MakeBoard();
    mBoard->SetPracticeBoard(theLevelName);
    mBoard->SetStartLevel(theStartLevel);
    mBoard->SetIsEndless(endless);
    mBoard->Reset(true);
    if (mProfile->mShowHelpScreen)
    {
        ShowHelpScreen();
    }

    PlaySong(0, true, 0.01);
}

bool CircleShootApp::CheckSaveGame(bool showConfirm)
{
    std::string aSaveGameName = GetSaveGameName(mIsPractice, mProfile->mId);
    if (!ReadBufferFromFile(aSaveGameName, &mSaveGameBuffer))
        return false;

    DataReader aReader;
    aReader.OpenMemory(mSaveGameBuffer.GetDataPtr(), mSaveGameBuffer.GetDataLen(), false);
    if (aReader.ReadLong() != gSaveGameVersion)
    {
        EraseFile(aSaveGameName);
        mSaveGameBuffer.Clear();
        return false;
    }

    std::string aVerboseLevelString;
    std::string aLevelDisplayName;
    bool aIsPractice = aReader.ReadBool();
    aReader.ReadString(aVerboseLevelString);
    aReader.ReadString(aLevelDisplayName);
    int aScore = aReader.ReadLong();
    if (showConfirm)
    {
        if (aScore > 0)
        {
            DoConfirmContinueDialog(aVerboseLevelString, aLevelDisplayName, aScore);
        }
        else
        {
            EraseFile(aSaveGameName);
            mSaveGameBuffer.Clear();
        }
    }
    else
    {
        EraseFile(aSaveGameName);
    }

    return true;
}

void CircleShootApp::StartSavedGame(bool showConfirm)
{
    MakeBoard();
    mBoard->SetStartLevel(0);
    mBoard->LoadGame(mSaveGameBuffer);
    mSaveGameBuffer.Clear();
    if (!showConfirm)
    {
        if (mProfile->mShowHelpScreen)
        {
            ShowHelpScreen();
        }
        else
        {
            DoGetReadyDialog();
        }
    }
    PlaySong(0, true, 0.01);
}

void CircleShootApp::SaveProfile()
{
    if (mProfile)
    {
        mProfile->SaveDetails();
    }
}

void CircleShootApp::LoadingThreadProc()
{
    const char *resourceGroups[5];
    resourceGroups[0] = "Register";
    resourceGroups[1] = "LoadingThread";
    resourceGroups[2] = "MainMenu";
    resourceGroups[3] = "AdventureScreen";
    resourceGroups[4] = "GauntletScreen";

    mUnk28 = 0;
    mNumLoadingThreadTasks = 0;
    int i;

    for (i = 0; i < 5; i++)
    {
        mNumLoadingThreadTasks +=
            mResourceManager->GetNumResources(resourceGroups[i]);
    }
    ++mNumLoadingThreadTasks;

    i = 0;
    for (;;)
    {
        mResourceManager->StartLoadResources(resourceGroups[i]);

        while (mResourceManager->LoadNextResource())
            ++mCompletedLoadingThreadTasks;

        if (mResourceManager->HadError() ||
            i == 0 && !Sexy::ExtractResourcesByName(mResourceManager,
                                                    resourceGroups[0]))
        {
            break;
        }

        ++mUnk28;
        ++i;

        if (i == 5)
        {
            Sexy::SharedImageRef checkBoxLine = mResourceManager->GetImage("IMAGE_DIALOG_CHECKBOXLINE");
            if (checkBoxLine.mSharedImage != NULL)
            {
                Sexy::MemoryImage *image = new MemoryImage(this);
                image->Create(20, checkBoxLine->mHeight);

                Sexy::Graphics g(image);

                for (int j = 0; j != 20; ++j)
                    g.DrawImage(checkBoxLine, j, 0);

                mResourceManager->ReplaceImage("IMAGE_DIALOG_CHECKBOXLINE", image);
            }

            Sexy::SharedImageRef ballShadow = mResourceManager->GetImage("IMAGE_BALL_SHADOW");
            if (ballShadow.mSharedImage != NULL)
            {
                Sexy::MemoryImage *image = new MemoryImage(this);
                image->Create(ballShadow->mWidth, ballShadow->mHeight);

                Sexy::Graphics g(image);
                g.SetColorizeImages(true);
                g.SetColor(Sexy::Color(0, 0, 0, 96));
                g.DrawImage(ballShadow, 0, 0);

                mResourceManager->ReplaceImage("IMAGE_BALL_SHADOW", image);
            }

            Sexy::Font *main8Font = mResourceManager->GetFont("FONT_MAIN8");
            if (main8Font != NULL)
            {
                Sexy::ImageFont *imFont = reinterpret_cast<Sexy::ImageFont *>(main8Font);
                imFont->AddTag("Outline");

                mResourceManager->ReplaceFont("FONT_MAIN8OUTLINE", imFont);
            }

            int v10 = 1;
            while (Sexy::ExtractResourcesByName(mResourceManager, resourceGroups[v10]))
            {
                if (++v10 >= 5)
                {
                    ++mCompletedLoadingThreadTasks;
                    return;
                }
            }

            break;
        }
    }

    ShowResourceError();
    mLoadingFailed = true;
}

void CircleShootApp::LoadingThreadCompleted()
{
    if (ShouldCheckForUpdate())
    {
        DoConfirmCheckForUpdatesDialog();
    }
}

void CircleShootApp::FinishStatsDialog(bool confirm)
{
    KillDialog(DialogType_Stats);
    if (mBoard == NULL)
        return;

    if (!mBoard->IsGameOver())
    {
        mBoard->Pause(false, true);
    }
    else if (mBoard->IsPracticeMode())
    {
        ShowPracticeScreen(false);
    }
    else if (!mBoard->IsWinning())
    {
        ShowAdventureScreen(false, false);
    }
    else if (mBoard->GetCurrentStage() < 12)
    {
        ShowAdventureScreen(false, true);
    }
    else
    {
        ShowCreditsScreen(true);
    }
}

void CircleShootApp::FinishConfirmQuitDialog(bool confirm)
{
    KillDialog(DialogType_ConfirmQuit);

    if (confirm)
    {
        Shutdown();
    }
}

void CircleShootApp::DoStatsDialog(bool slide, bool doCounter)
{
    if (mBoard == NULL)
        return;

    mBoard->Pause(true, true);

    StatsDialog *aDialog = new StatsDialog(mBoard, doCounter);
    SetupDialog(aDialog, 460);
    AddDialog(DialogType_Stats, aDialog);

    if (slide)
    {
        mWidgetMover->MoveWidget(
            aDialog,
            aDialog->mX,
            aDialog->mHeight + 480,
            aDialog->mX,
            aDialog->mY,
            false);
    }
}

void CircleShootApp::DoNextTempleDialog()
{
    mDidNextTempleDialog = true;
    DoDialog(DialogType_NextTemple, true, "Enter Next Temple", "You are now going to enter the next temple.\nGet Ready!", "", Dialog::BUTTONS_OK_CANCEL);
}

void CircleShootApp::FinishNextTempleDialog(bool save)
{
    KillDialog(DialogType_NextTemple);

    if (save && CheckSaveGame(false))
    {
        StartSavedGame(true);
    }
    else if (mAdventureScreen)
    {
        mWidgetManager->SetFocus(mAdventureScreen);
    }
}

void CircleShootApp::DoUserDialog()
{
    KillDialog(DialogType_User);
    UserDialog *aDialog = new UserDialog();
    SetupDialog(aDialog, 400);
    AddDialog(DialogType_User, aDialog);
}

void CircleShootApp::DoCreateUserDialog()
{
    KillDialog(DialogType_CreateUser);
    CreateUserDialog *aDialog = new CreateUserDialog(false);
    SetupDialog(aDialog, 400);
    AddDialog(DialogType_CreateUser, aDialog);
}

void CircleShootApp::DoRenameUserDialog(const std::string &theName)
{
    KillDialog(DialogType_RenameUser);
    CreateUserDialog *aDialog = new CreateUserDialog(true);
    aDialog->SetName(theName);
    SetupDialog(aDialog, 400);
    AddDialog(DialogType_RenameUser, aDialog);
}

void CircleShootApp::DoConfirmDeleteUserDialog(const std::string &theName)
{
    KillDialog(DialogType_ConfirmDeleteUser);

    std::string aText = Sexy::StrFormat("This will permanently remove '%s' from the player roster!", theName.c_str());
    DoDialog(DialogType_ConfirmDeleteUser, true, "Are You Sure?", aText, "", Dialog::BUTTONS_YES_NO);
}

void CircleShootApp::FinishUserDialog(bool confirm)
{
    UserDialog *aDialog = (UserDialog *)GetDialog(DialogType_User);
    if (!aDialog)
        return;

    if (confirm)
    {
        std::string aName = aDialog->GetSelName();
        UserProfile *aProfile = mProfileMgr->GetProfile(aName);

        if (aProfile)
        {
            mProfile = aProfile;
            mWidgetManager->MarkAllDirty();
            if (mMainMenu)
            {
                mMainMenu->SyncProfile();
            }
        }
    }

    KillDialog(DialogType_User);
}

void CircleShootApp::FinishCreateUserDialog(bool confirm)
{
    CreateUserDialog *aDialog = (CreateUserDialog *)GetDialog(DialogType_CreateUser);
    if (!aDialog)
        return;

    std::string aName = aDialog->GetName();
    if (confirm && aName.empty())
    {
        DoDialog(DialogType_NameEntry, true, "Enter Your Name",
                 "Enter your name to create a new user profile for storing high score data and games in progress.",
                 "OK", Dialog::BUTTONS_FOOTER);
        return;
    }

    if (mProfile)
    {
        if (!confirm)
        {
            KillDialog(DialogType_CreateUser);
            return;
        }
    }
    else if (!confirm || aName.empty())
    {
        DoDialog(DialogType_NameEntry, true, "Enter Your Name",
                 "Enter your name to create a new user profile for storing high score data and games in progress.",
                 "OK", Dialog::BUTTONS_FOOTER);
        return;
    }

    UserProfile *aProfile = mProfileMgr->AddProfile(aName);
    if (aProfile)
    {
        mProfileMgr->Save();
        mProfile = aProfile;
        KillDialog(DialogType_User);
        KillDialog(DialogType_CreateUser);
        mWidgetManager->MarkAllDirty();
        if (mMainMenu)
        {
            mMainMenu->SyncProfile();
        }
    }
    else
    {
        // yup, it's 10 here
        DoDialog(DialogType_NameEntry, true, "Name Conflict",
                 "The name you entered is already being used.  Please enter a unique player name.",
                 "OK", Dialog::BUTTONS_FOOTER);
    }
}

void CircleShootApp::FinishRenameUserDialog(bool confirm)
{
    if (!confirm)
    {
        KillDialog(DialogType_RenameUser);
        return;
    }

    UserDialog *aUserDialog = (UserDialog *)GetDialog(DialogType_User);
    CreateUserDialog *aCreateDialog = (CreateUserDialog *)GetDialog(DialogType_RenameUser);
    if (!aUserDialog || !aCreateDialog)
        return;

    std::string aSelName = aUserDialog->GetSelName();
    std::string aNewName = aCreateDialog->GetName();

    if (!aNewName.empty())
    {
        int cmp = stricmp(aSelName.c_str(), aNewName.c_str());
        if (mProfileMgr->RenameProfile(aSelName, aNewName))
        {
            mProfileMgr->Save();

            if (!cmp)
            {
                mProfile = mProfileMgr->GetProfile(aNewName);
            }

            aUserDialog->FinishRenameUser(aNewName);
            mWidgetManager->MarkAllDirty();
            KillDialog(DialogType_RenameUser);
        }
        else
        {
            DoDialog(DialogType_NameConflict, true, "Name Conflict",
                     "The name you entered is already being used.  Please enter a unique player name.",
                     "OK", Dialog::BUTTONS_FOOTER);
        }
    }
}

void CircleShootApp::FinishConfirmDeleteUserDialog(bool confirm)
{
    KillDialog(DialogType_ConfirmDeleteUser);
    if (!confirm)
        return;

    UserDialog *aDialog = (UserDialog *)GetDialog(DialogType_User);
    if (!aDialog)
        return;

    std::string aCurProfileName = mProfile ? mProfile->mName : "";
    std::string aSelName = aDialog->GetSelName();

    if (aSelName == aCurProfileName)
    {
        mProfile = NULL;
    }

    mProfileMgr->DeleteProfile(aSelName);
    aDialog->FinishDeleteUser();

    if (!mProfile)
    {
        std::string aNewName = aDialog->GetSelName();
        mProfile = mProfileMgr->GetProfile(aNewName);
        if (!mProfile)
        {
            mProfile = mProfileMgr->GetAnyProfile();
        }
    }

    mProfileMgr->Save();

    if (!mProfile)
    {
        DoCreateUserDialog();
    }

    mWidgetManager->MarkAllDirty();

    if (mMainMenu)
    {
        mMainMenu->SyncProfile();
    }
}

void CircleShootApp::DoRegisterDialog()
{
}

void CircleShootApp::DoCheckForUpdatesDialog()
{
}

void CircleShootApp::DoConfirmMainMenuDialog()
{
    if (mBoard && mBoard->NeedSaveGame())
    {
        Dialog *aDialog = DoDialog(DialogType_ConfirmMainMenu, true, "Leave Game?", "Your game session will be saved upon leaving. Do you want to continue?", "", Dialog::BUTTONS_OK_CANCEL);
        aDialog->mYesButton->mLabel = "Leave";

        OptionsDialog *aDialogOptions = (OptionsDialog *)GetDialog(DialogType_Options);
        if (aDialogOptions)
        {
            aDialog->Resize(aDialog->mX, aDialogOptions->mY + aDialogOptions->mHeight - aDialog->mHeight, aDialog->mWidth, aDialog->mHeight);
        }
    }
    else
    {
        ShowMainMenu();
    }
}

void CircleShootApp::FinishUpdateDialogs(int theDialogId, bool confirm)
{
}

void CircleShootApp::DoConfirmQuitDialog()
{
    DoDialog(DialogType_ConfirmQuit, true, "Quit Zuma?", "Are you sure you want to\nquit the game?", "", Dialog::BUTTONS_YES_NO);
}

void CircleShootApp::SwitchSong(int id)
{
    if (this->mLastSong == id)
        return;

    // Entering danger (song 36): switch immediately.
    // Leaving danger / other switches: keep the normal 5s debounce.
    if (id == 36 || (GetTickCount() - this->mLastSongSwitchTime) >= 5000)
        PlaySong(id, true, 0.01);
}

void CircleShootApp::DoOptionsDialog()
{
    if (mBoard != NULL)
    {
        mBoard->Pause(true, true);
    }

    Dialog *dialog = new OptionsDialog(mBoard != NULL);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_Options, dialog);
}

void CircleShootApp::DoModesDialog()
{
    Dialog *dialog = new ModesDialog();
    dialog->SetHeaderFont(Sexy::FONT_TITLE);
    dialog->SetLinesFont(Sexy::FONT_DIALOG);
    dialog->SetColor(0, Sexy::Color(203, 201, 187));
    dialog->SetColor(1, Sexy::Color(0xD5E520));
    dialog->Resize(0, 0, CIRCLE_WINDOW_WIDTH, CIRCLE_WINDOW_HEIGHT);
    SetupButton(dialog->mYesButton, 3);
    SetupButton(dialog->mNoButton, 3);
    AddDialog(DialogType_Modes, dialog);

    // Mouse wheel goes to the focused widget, so focus the dialog to let the
    // wheel scroll the modes list. KillDialog gives focus back to the board
    // or main menu once the last dialog closes.
    mWidgetManager->SetFocus(dialog);
}

void CircleShootApp::DoColorsBanDialog()
{
    if (GetDialog(DialogType_ColorsBan) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    bool initialBanned[MAX_BALL_COLORS];
    bool initialRandom = mColorsBanRandom;
    int initialCount = mColorsBanRandomCount;
    if (modes != NULL)
    {
        modes->GetBannedColors(initialBanned);
        initialRandom = modes->GetColorsBanRandom();
        initialCount = modes->GetColorsBanRandomCount();
    }
    else
    {
        for (int i = 0; i < MAX_BALL_COLORS; i++)
            initialBanned[i] = mBannedColors[i];
    }

    Dialog *dialog = new ColorsBanDialog(initialBanned, initialRandom, initialCount);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_ColorsBan, dialog);
}

void CircleShootApp::DoUnpoweredDialog()
{
    if (GetDialog(DialogType_Unpowered) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    bool initialDisabled[PowerType_Max];
    if (modes != NULL)
        modes->GetDisabledPowerUps(initialDisabled);
    else
    {
        for (int i = 0; i < PowerType_Max; i++)
            initialDisabled[i] = mDisabledPowerUps[i];
    }

    Dialog *dialog = new UnpoweredDialog(initialDisabled);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_Unpowered, dialog);
}

void CircleShootApp::DoSonicDialog()
{
    if (GetDialog(DialogType_Sonic) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    float initialMult = (modes != NULL) ? modes->GetChainSpeedMultiplier() : mChainSpeedMultiplier;

    Dialog *dialog = new SonicDialog(initialMult);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_Sonic, dialog);
}

void CircleShootApp::DoMovingHoleDialog()
{
    if (GetDialog(DialogType_MovingHole) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int initialSpeed = (modes != NULL) ? modes->GetMovingHoleSpeed() : mMovingHoleSpeed;

    Dialog *dialog = new MovingHoleDialog(initialSpeed);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_MovingHole, dialog);
}

void CircleShootApp::DoChainCountDialog()
{
    if (GetDialog(DialogType_ChainCount) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int initialThreshold = (modes != NULL) ? modes->GetChainBonusThreshold() : mChainBonusThreshold;
    if (initialThreshold < 1 || initialThreshold > 20)
        initialThreshold = 5;
    bool disableBonus = (modes != NULL) ? modes->GetChainBonusDisabled() : mChainBonusDisabled;

    Dialog *dialog = new ChainCountDialog(initialThreshold, disableBonus);
    SetupDialog(dialog, 420);
    AddDialog(DialogType_ChainCount, dialog);
}

void CircleShootApp::DoColorShiftDialog()
{
    if (GetDialog(DialogType_ColorShift) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    float initialHz = (modes != NULL) ? modes->GetColorShiftHz() : mColorShiftHz;
    bool randomMap = (modes != NULL) ? modes->GetColorShiftRandom() : mColorShiftRandom;
    int initialMap[MAX_BALL_COLORS];
    bool initialEnabled[MAX_BALL_COLORS];
    if (modes != NULL)
    {
        modes->GetColorShiftMap(initialMap);
        modes->GetColorShiftEnabled(initialEnabled);
    }
    else
    {
        for (int i = 0; i < MAX_BALL_COLORS; i++)
        {
            initialMap[i] = mColorShiftMap[i];
            initialEnabled[i] = mColorShiftEnabled[i];
        }
    }

    Dialog *dialog = new ColorShiftDialog(initialHz, initialMap, initialEnabled, randomMap);
    SetupDialog(dialog, 420);
    AddDialog(DialogType_ColorShift, dialog);
}

void CircleShootApp::DoColorShiftTargetDialog(int theSrcColor, int initialDest)
{
    if (GetDialog(DialogType_ColorShiftTarget) != NULL)
        return;

    Dialog *dialog = new ColorShiftTargetDialog(theSrcColor, initialDest);
    SetupDialog(dialog, 380);
    AddDialog(DialogType_ColorShiftTarget, dialog);
}

void CircleShootApp::DoInvisibleDialog()
{
    if (GetDialog(DialogType_Invisible) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    float duration = (modes != NULL) ? modes->GetInvisibleDurationSec() : mInvisibleDurationSec;
    float interval = (modes != NULL) ? modes->GetInvisibleIntervalSec() : mInvisibleIntervalSec;
    int percent = (modes != NULL) ? modes->GetInvisiblePercent() : mInvisiblePercent;

    Dialog *dialog = new InvisibleDialog(duration, interval, percent);
    SetupDialog(dialog, 420);
    AddDialog(DialogType_Invisible, dialog);
}

void CircleShootApp::DoKillerBallDialog()
{
    if (GetDialog(DialogType_KillerBall) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    float interval = (modes != NULL) ? modes->GetKillerBallIntervalSec() : mKillerBallIntervalSec;
    float flight = (modes != NULL) ? modes->GetKillerBallFlightSec() : mKillerBallFlightSec;

    Dialog *dialog = new KillerBallDialog(interval, flight);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_KillerBall, dialog);
}

void CircleShootApp::DoShootSpeedDialog()
{
    if (GetDialog(DialogType_ShootSpeed) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    float multiplier = (modes != NULL) ? modes->GetShootSpeedMultiplier() : mShootSpeedMultiplier;
    bool instant = (modes != NULL) ? modes->GetShootSpeedInstant() : (mShootSpeedInstant || mLightSpeedMode);

    Dialog *dialog = new ShootSpeedDialog(multiplier, instant);
    SetupDialog(dialog, 420);
    AddDialog(DialogType_ShootSpeed, dialog);
}

void CircleShootApp::DoMultiFrogDialog()
{
    if (GetDialog(DialogType_MultiFrog) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int count = (modes != NULL) ? modes->GetMultiFrogCount() : mMultiFrogCount;

    Dialog *dialog = new MultiFrogDialog(count);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_MultiFrog, dialog);
}

void CircleShootApp::DoMultiGameDialog()
{
    if (GetDialog(DialogType_MultiGame) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int count = (modes != NULL) ? modes->GetMultiGameCount() : mMultiGameCount;

    Dialog *dialog = new MultiGameDialog(count);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_MultiGame, dialog);
}

void CircleShootApp::DoLockedAimDialog()
{
    if (GetDialog(DialogType_LockedAim) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int count = (modes != NULL) ? modes->GetLockedAimCount() : mLockedAimCount;

    Dialog *dialog = new LockedAimDialog(count);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_LockedAim, dialog);
}

void CircleShootApp::DoMiniGameDialog()
{
    if (GetDialog(DialogType_MiniGame) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int percent = (modes != NULL) ? modes->GetMiniGamePercent() : mMiniGamePercent;

    Dialog *dialog = new MiniGameDialog(percent);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_MiniGame, dialog);
}

void CircleShootApp::PlaySample(int theSoundNum)
{
    if (mMuteGameSfx)
        return;
    SexyAppBase::PlaySample(theSoundNum);
}

void CircleShootApp::PlaySample(int theSoundNum, int thePan)
{
    if (mMuteGameSfx)
        return;
    SexyAppBase::PlaySample(theSoundNum, thePan);
}

void CircleShootApp::DoLevelSwapDialog()
{
    if (GetDialog(DialogType_LevelSwap) != NULL)
        return;

    ModesDialog *modes = (ModesDialog *)GetDialog(DialogType_Modes);
    int sec = (modes != NULL) ? modes->GetLevelSwapIntervalSec() : mLevelSwapIntervalSec;

    Dialog *dialog = new LevelSwapDialog(sec);
    SetupDialog(dialog, 400);
    AddDialog(DialogType_LevelSwap, dialog);
}

void CircleShootApp::DoModeHelpDialog(const std::string &theTitle, const std::string &theDescription)
{
    KillDialog(DialogType_ModeHelp);
    Dialog *dialog = DoDialog(DialogType_ModeHelp, true, theTitle, theDescription, "OK", Dialog::BUTTONS_FOOTER);
    SetupDialog(dialog, 380);
}

void CircleShootApp::DoConfirmContinueDialog(const std::string &theVerboseLevelString, const std::string &theDisplayName, int theScore)
{
    std::string aScore = Sexy::StrFormat("%s (%s)\r\nScore: %d\r\n", theVerboseLevelString.c_str(), theDisplayName.c_str(), theScore);
    std::string aText = "Your game was saved when you quit.  If you do not continue now, the game will be lost.\r\n"
                        "\r\n"
                        "Do you want to continue your last game?"
                        "\r\n"
                        "\r\n" +
                        aScore;

    Dialog *aDialog = new ConfirmContinueDialog(aText);
    SetupDialog(aDialog, 348);
    AddDialog(DialogType_ConfirmContinue, aDialog);
}

void CircleShootApp::DoGetReadyDialog()
{
    if (mDialogMap.empty())
    {
        DoDialog(DialogType_GetReady, true, "GO", "", "Get Ready!", Dialog::BUTTONS_FOOTER);
        if (mBoard)
        {
            mBoard->Pause(true, true);
        }

        mBoard->SetShowBallsDuringPause(true);
        mBoard->SetFullPauseFade();
    }
}

void CircleShootApp::PlaySong(int id, bool fade, double fadeSpeed)
{
    if (this->mLastSong != id)
    {
        int prevSong = mSongId;

        if (fade)
        {
            mSongId = (mSongId + 1) % 2;
            mMusicInterface->FadeOut(prevSong, true, fadeSpeed);
            mMusicInterface->FadeIn(mSongId, id, fadeSpeed * 0.5);
        }
        else
        {
            mMusicInterface->PlayMusic(mSongId, id);
        }

        mLastSong = id;
        mLastSongSwitchTime = GetTickCount();
    }
}

void CircleShootApp::FinishGetReadyDialog()
{
    KillDialog(DialogType_GetReady);
    if (mBoard)
    {
        mBoard->Pause(false, true);
    }
}

void CircleShootApp::FinishConfirmContinueDialog(bool startGame)
{
    KillDialog(DialogType_ConfirmContinue);

    std::string aSaveGameName = GetSaveGameName(mIsPractice, mProfile->mId);
    EraseFile(aSaveGameName);

    if (startGame)
    {
        StartSavedGame(true);
    }
    else if (mIsPractice)
    {
        ShowPracticeScreen(false);
    }
    else
    {
        ShowAdventureScreen(false, false);
    }
}

void CircleShootApp::FinishConfirmContinueDialogCancel()
{
    KillDialog(DialogType_ConfirmContinue);
    mSaveGameBuffer.Clear();
}

void CircleShootApp::FinishOptionsDialog(bool saveSettings)
{
    Sexy::OptionsDialog *dialog = (OptionsDialog *)GetDialog(DialogType_Options);
    if (dialog != NULL)
    {
        if (saveSettings)
        {
            bool fullscreen = dialog->mFullScreenCheckbox->IsChecked();
            bool acceleration = dialog->m3DAccelCheckbox->IsChecked();
            SwitchScreenMode(fullscreen != true, acceleration);
            bool cursorsEnabled = dialog->mCustomCursorsCheckbox->IsChecked();
            EnableCustomCursors(cursorsEnabled);
            ClearUpdateBacklog();
        }

        KillDialog(0);
        if (mBoard)
        {
            mBoard->Pause(false, true);
        }
    }
}

void CircleShootApp::FinishModesDialog(bool apply)
{
    ModesDialog *dialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (dialog == NULL)
        return;

    // Copy session state before any dialog teardown.
    bool colorsBan = false;
    bool unpowered = false;
    bool noSwap = false;
    bool sonic = false;
    bool uglyChain = false;
    bool movingHole = false;
    bool comboless = false;
    bool gapFree = false;
    bool chainCount = false;
    bool bankrupt = false;
    bool colorShift = false;
    bool invisible = false;
    bool baseMinimum = false;
    bool autoAdvance = false;
    bool killerBall = false;
    bool shootSpeed = false;
    bool multiFrog = false;
    bool nonStop = false;
    bool levelSwap = false;
    bool missileStrike = false;
    bool multiGame = false;
    bool lockedAim = false;
    int lockedAimCount = 4;
    bool miniGame = false;
    int miniGamePercent = 70;
    int levelSwapIntervalSec = 5;
    bool bannedColors[MAX_BALL_COLORS];
    bool disabledPowerUps[PowerType_Max];
    float chainSpeed = 1.0f;
    int movingHoleSpeed = 20;
    int chainBonusThreshold = 5;
    bool chainBonusDisabled = false;
    float colorShiftHz = 3.0f;
    int colorShiftMap[MAX_BALL_COLORS];
    bool colorShiftRandom = true;
    bool colorShiftEnabled[MAX_BALL_COLORS];
    float invisibleDurationSec = 3.0f;
    float invisibleIntervalSec = 5.0f;
    int invisiblePercent = 50;
    float killerBallIntervalSec = 10.0f;
    float killerBallFlightSec = 10.0f;
    float shootSpeedMultiplier = 1.0f;
    bool shootSpeedInstant = false;
    bool colorsBanRandom = false;
    int colorsBanRandomCount = 1;
    int multiFrogCount = 2;
    int multiGameCount = 2;
    for (int i = 0; i < MAX_BALL_COLORS; i++)
    {
        colorShiftMap[i] = (i + 1) % MAX_BALL_COLORS;
        colorShiftEnabled[i] = true;
    }

    if (apply)
    {
        colorsBan = dialog->IsColorsBanSelected();
        dialog->GetBannedColors(bannedColors);
        colorsBanRandom = dialog->GetColorsBanRandom();
        colorsBanRandomCount = dialog->GetColorsBanRandomCount();
        unpowered = dialog->IsUnpoweredSelected();
        dialog->GetDisabledPowerUps(disabledPowerUps);
        noSwap = dialog->IsNoSwapSelected();
        sonic = dialog->IsSonicSelected();
        uglyChain = dialog->IsUglyChainSelected();
        movingHole = dialog->IsMovingHoleSelected();
        comboless = dialog->IsCombolessSelected();
        gapFree = dialog->IsGapFreeSelected();
        chainCount = dialog->IsChainCountSelected();
        bankrupt = dialog->IsBankruptSelected();
        colorShift = dialog->IsColorShiftSelected();
        invisible = dialog->IsInvisibleSelected();
        baseMinimum = dialog->IsBaseMinimumSelected();
        autoAdvance = dialog->IsAutoAdvanceSelected();
        killerBall = dialog->IsKillerBallSelected();
        shootSpeed = dialog->IsShootSpeedSelected();
        multiFrog = dialog->IsMultiFrogSelected();
        nonStop = dialog->IsNonStopSelected();
        levelSwap = dialog->IsLevelSwapSelected();
        missileStrike = dialog->IsMissileStrikeSelected();
        multiGame = dialog->IsMultiGameSelected();
        multiGameCount = dialog->GetMultiGameCount();
        lockedAim = dialog->IsLockedAimSelected();
        lockedAimCount = dialog->GetLockedAimCount();
        miniGame = dialog->IsMiniGameSelected();
        miniGamePercent = dialog->GetMiniGamePercent();
        levelSwapIntervalSec = dialog->GetLevelSwapIntervalSec();
        chainSpeed = dialog->GetChainSpeedMultiplier();
        movingHoleSpeed = dialog->GetMovingHoleSpeed();
        chainBonusThreshold = dialog->GetChainBonusThreshold();
        chainBonusDisabled = dialog->GetChainBonusDisabled();
        colorShiftHz = dialog->GetColorShiftHz();
        dialog->GetColorShiftMap(colorShiftMap);
        dialog->GetColorShiftEnabled(colorShiftEnabled);
        colorShiftRandom = dialog->GetColorShiftRandom();
        invisibleDurationSec = dialog->GetInvisibleDurationSec();
        invisibleIntervalSec = dialog->GetInvisibleIntervalSec();
        invisiblePercent = dialog->GetInvisiblePercent();
        killerBallIntervalSec = dialog->GetKillerBallIntervalSec();
        killerBallFlightSec = dialog->GetKillerBallFlightSec();
        shootSpeedMultiplier = dialog->GetShootSpeedMultiplier();
        shootSpeedInstant = dialog->GetShootSpeedInstant();
        multiFrogCount = dialog->GetMultiFrogCount();
    }

    dialog->PrepareClose();

    KillDialog(DialogType_ColorsBan);
    KillDialog(DialogType_Unpowered);
    KillDialog(DialogType_Sonic);
    KillDialog(DialogType_MovingHole);
    KillDialog(DialogType_ChainCount);
    KillDialog(DialogType_ColorShiftTarget);
    KillDialog(DialogType_ColorShift);
    KillDialog(DialogType_Invisible);
    KillDialog(DialogType_KillerBall);
    KillDialog(DialogType_ShootSpeed);
    KillDialog(DialogType_MultiFrog);
    KillDialog(DialogType_LevelSwap);
    KillDialog(DialogType_MultiGame);
    KillDialog(DialogType_LockedAim);
    KillDialog(DialogType_MiniGame);
    KillDialog(DialogType_ModeHelp);
    KillDialog(DialogType_Modes);

    if (apply)
    {
        mColorsBanMode = colorsBan;
        for (int i = 0; i < MAX_BALL_COLORS; i++)
            mBannedColors[i] = bannedColors[i];
        mColorsBanRandom = colorsBanRandom;
        mColorsBanRandomCount = colorsBanRandomCount;
        RollRandomBannedColors();

        mUnpoweredMode = unpowered;
        for (int i = 0; i < PowerType_Max; i++)
            mDisabledPowerUps[i] = disabledPowerUps[i];

        mNoSwapMode = noSwap;
        mSonicMode = sonic;
        mMachineGunMode = false;
        mUglyChainMode = uglyChain;
        mMovingHoleMode = movingHole;
        mCombolessMode = comboless;
        mGapFreeMode = gapFree;
        mChainCountMode = chainCount;
        mBankruptMode = bankrupt;
        mColorShiftMode = colorShift;
        mInvisibleMode = invisible;
        mBaseMinimumMode = baseMinimum;
        mAutoAdvanceMode = autoAdvance;
        mChainSpeedMultiplier = chainSpeed;
        mMovingHoleSpeed = movingHoleSpeed;
        mChainBonusThreshold = chainBonusThreshold;
        mChainBonusDisabled = chainBonusDisabled;
        mColorShiftHz = colorShiftHz;
        for (int i = 0; i < MAX_BALL_COLORS; i++)
        {
            mColorShiftMap[i] = colorShiftMap[i];
            mColorShiftEnabled[i] = colorShiftEnabled[i];
        }
        mColorShiftRandom = colorShiftRandom;
        mInvisibleDurationSec = invisibleDurationSec;
        mInvisibleIntervalSec = invisibleIntervalSec;
        mInvisiblePercent = invisiblePercent;
        mKillerBallMode = killerBall;
        mKillerBallIntervalSec = killerBallIntervalSec;
        mKillerBallFlightSec = killerBallFlightSec;
        mShootSpeedMode = shootSpeed;
        mShootSpeedMultiplier = shootSpeedMultiplier;
        if (mShootSpeedMultiplier < 0.1f)
            mShootSpeedMultiplier = 0.1f;
        if (mShootSpeedMultiplier > 5.0f)
            mShootSpeedMultiplier = 5.0f;
        mShootSpeedInstant = shootSpeed && shootSpeedInstant;
        mLightSpeedMode = mShootSpeedMode && mShootSpeedInstant;
        mMultiFrogMode = multiFrog;
        mMultiFrogCount = multiFrogCount;
        if (mMultiFrogCount < 1)
            mMultiFrogCount = 1;
        if (mMultiFrogCount > 4)
            mMultiFrogCount = 4;
        mNonStopMode = nonStop;
        mLevelSwapMode = levelSwap;
        mMissileStrikeMode = missileStrike;
        mLockedAimMode = lockedAim;
        mLockedAimCount = lockedAimCount;
        if (mLockedAimCount < 1)
            mLockedAimCount = 1;
        if (mLockedAimCount > 6)
            mLockedAimCount = 6;
        mMiniGameMode = miniGame;
        mMiniGamePercent = miniGamePercent;
        if (mMiniGamePercent < 50)
            mMiniGamePercent = 50;
        if (mMiniGamePercent > 100)
            mMiniGamePercent = 100;
        gBallRadius = mMiniGameMode ? (kNormalBallRadius * mMiniGamePercent + 50) / 100 : kNormalBallRadius;
        mMultiGameMode = multiGame;
        mMultiGameCount = multiGameCount;
        if (mMultiGameCount < 1)
            mMultiGameCount = 1;
        if (mMultiGameCount > 4)
            mMultiGameCount = 4;
        // Multi game can't run together with Level swap or Multi-frog.
        if (mMultiGameMode)
        {
            mLevelSwapMode = false;
            mMultiFrogMode = false;
        }
        mLevelSwapIntervalSec = levelSwapIntervalSec;
        if (mLevelSwapIntervalSec < 1)
            mLevelSwapIntervalSec = 1;
        if (mLevelSwapIntervalSec > 60)
            mLevelSwapIntervalSec = 60;

        SaveModesToRegistry();
    }
}

// Modes are kept in the registry under PopCap\Zuma\Modes, next to the game's
// other settings, so they survive closing the game. Floats are stored as
// thousandths.
static const char *kModesKey = "Modes\\";

static std::string ModeValueName(const char *theName, int theIndex = -1)
{
    std::string aName = std::string(kModesKey) + theName;
    if (theIndex >= 0)
        aName += StrFormat("%d", theIndex);
    return aName;
}

static int FloatToMilli(float theValue)
{
    return (int)(theValue * 1000.0f + (theValue >= 0.0f ? 0.5f : -0.5f));
}

void CircleShootApp::SaveModesToRegistry()
{
    RegistryWriteInteger(ModeValueName("Version"), 1);

    RegistryWriteBoolean(ModeValueName("ColorsBan"), mColorsBanMode);
    RegistryWriteBoolean(ModeValueName("ColorsBanRandom"), mColorsBanRandom);
    RegistryWriteInteger(ModeValueName("ColorsBanRandomCount"), mColorsBanRandomCount);
    for (int i = 0; i < MAX_BALL_COLORS; i++)
        RegistryWriteBoolean(ModeValueName("BannedColor", i), mBannedColors[i]);

    RegistryWriteBoolean(ModeValueName("Unpowered"), mUnpoweredMode);
    for (int i = 0; i < PowerType_Max; i++)
        RegistryWriteBoolean(ModeValueName("DisabledPowerUp", i), mDisabledPowerUps[i]);

    RegistryWriteBoolean(ModeValueName("NoSwap"), mNoSwapMode);
    RegistryWriteBoolean(ModeValueName("Sonic"), mSonicMode);
    RegistryWriteInteger(ModeValueName("ChainSpeedMilli"), FloatToMilli(mChainSpeedMultiplier));
    RegistryWriteBoolean(ModeValueName("UglyChain"), mUglyChainMode);
    RegistryWriteBoolean(ModeValueName("MovingHole"), mMovingHoleMode);
    RegistryWriteInteger(ModeValueName("MovingHoleSpeed"), mMovingHoleSpeed);
    RegistryWriteBoolean(ModeValueName("Comboless"), mCombolessMode);
    RegistryWriteBoolean(ModeValueName("GapFree"), mGapFreeMode);
    RegistryWriteBoolean(ModeValueName("ChainCount"), mChainCountMode);
    RegistryWriteInteger(ModeValueName("ChainBonusThreshold"), mChainBonusThreshold);
    RegistryWriteBoolean(ModeValueName("ChainBonusDisabled"), mChainBonusDisabled);
    RegistryWriteBoolean(ModeValueName("Bankrupt"), mBankruptMode);

    RegistryWriteBoolean(ModeValueName("ColorShift"), mColorShiftMode);
    RegistryWriteInteger(ModeValueName("ColorShiftMilli"), FloatToMilli(mColorShiftHz));
    RegistryWriteBoolean(ModeValueName("ColorShiftRandom"), mColorShiftRandom);
    for (int i = 0; i < MAX_BALL_COLORS; i++)
    {
        RegistryWriteInteger(ModeValueName("ColorShiftMap", i), mColorShiftMap[i]);
        RegistryWriteBoolean(ModeValueName("ColorShiftEnabled", i), mColorShiftEnabled[i]);
    }

    RegistryWriteBoolean(ModeValueName("Invisible"), mInvisibleMode);
    RegistryWriteInteger(ModeValueName("InvisibleDurationMilli"), FloatToMilli(mInvisibleDurationSec));
    RegistryWriteInteger(ModeValueName("InvisibleIntervalMilli"), FloatToMilli(mInvisibleIntervalSec));
    RegistryWriteInteger(ModeValueName("InvisiblePercent"), mInvisiblePercent);

    RegistryWriteBoolean(ModeValueName("BaseMinimum"), mBaseMinimumMode);
    RegistryWriteBoolean(ModeValueName("AutoAdvance"), mAutoAdvanceMode);

    RegistryWriteBoolean(ModeValueName("KillerBall"), mKillerBallMode);
    RegistryWriteInteger(ModeValueName("KillerBallIntervalMilli"), FloatToMilli(mKillerBallIntervalSec));
    RegistryWriteInteger(ModeValueName("KillerBallFlightMilli"), FloatToMilli(mKillerBallFlightSec));

    RegistryWriteBoolean(ModeValueName("ShootSpeed"), mShootSpeedMode);
    RegistryWriteInteger(ModeValueName("ShootSpeedMilli"), FloatToMilli(mShootSpeedMultiplier));
    RegistryWriteBoolean(ModeValueName("ShootSpeedInstant"), mShootSpeedInstant);

    RegistryWriteBoolean(ModeValueName("MultiFrog"), mMultiFrogMode);
    RegistryWriteInteger(ModeValueName("MultiFrogCount"), mMultiFrogCount);
    RegistryWriteBoolean(ModeValueName("NonStop"), mNonStopMode);
    RegistryWriteBoolean(ModeValueName("LevelSwap"), mLevelSwapMode);
    RegistryWriteInteger(ModeValueName("LevelSwapIntervalSec"), mLevelSwapIntervalSec);
    RegistryWriteBoolean(ModeValueName("MissileStrike"), mMissileStrikeMode);
    RegistryWriteBoolean(ModeValueName("MultiGame"), mMultiGameMode);
    RegistryWriteInteger(ModeValueName("MultiGameCount"), mMultiGameCount);
    RegistryWriteBoolean(ModeValueName("LockedAim"), mLockedAimMode);
    RegistryWriteInteger(ModeValueName("LockedAimCount"), mLockedAimCount);
    RegistryWriteBoolean(ModeValueName("MiniGame"), mMiniGameMode);
    RegistryWriteInteger(ModeValueName("MiniGamePercent"), mMiniGamePercent);
}

// Each value is read only if present, so a missing value keeps its default.
static void ReadModeBool(CircleShootApp *theApp, const char *theName, bool *theValue, int theIndex = -1)
{
    bool aValue;
    if (theApp->RegistryReadBoolean(ModeValueName(theName, theIndex), &aValue))
        *theValue = aValue;
}

static void ReadModeInt(CircleShootApp *theApp, const char *theName, int *theValue, int theMin, int theMax, int theIndex = -1)
{
    int aValue;
    if (theApp->RegistryReadInteger(ModeValueName(theName, theIndex), &aValue))
    {
        if (aValue < theMin)
            aValue = theMin;
        if (aValue > theMax)
            aValue = theMax;
        *theValue = aValue;
    }
}

static void ReadModeMilli(CircleShootApp *theApp, const char *theName, float *theValue, float theMin, float theMax)
{
    int aValue;
    if (theApp->RegistryReadInteger(ModeValueName(theName), &aValue))
    {
        float aFloat = aValue / 1000.0f;
        if (aFloat < theMin)
            aFloat = theMin;
        if (aFloat > theMax)
            aFloat = theMax;
        *theValue = aFloat;
    }
}

void CircleShootApp::LoadModesFromRegistry()
{
    int aVersion = 0;
    if (!RegistryReadInteger(ModeValueName("Version"), &aVersion) || aVersion < 1)
        return;

    ReadModeBool(this, "ColorsBan", &mColorsBanMode);
    ReadModeBool(this, "ColorsBanRandom", &mColorsBanRandom);
    ReadModeInt(this, "ColorsBanRandomCount", &mColorsBanRandomCount, 1, 5);
    for (int i = 0; i < MAX_BALL_COLORS; i++)
        ReadModeBool(this, "BannedColor", &mBannedColors[i], i);

    ReadModeBool(this, "Unpowered", &mUnpoweredMode);
    for (int i = 0; i < PowerType_Max; i++)
        ReadModeBool(this, "DisabledPowerUp", &mDisabledPowerUps[i], i);

    ReadModeBool(this, "NoSwap", &mNoSwapMode);
    ReadModeBool(this, "Sonic", &mSonicMode);
    ReadModeMilli(this, "ChainSpeedMilli", &mChainSpeedMultiplier, 0.01f, 100.0f);
    ReadModeBool(this, "UglyChain", &mUglyChainMode);
    ReadModeBool(this, "MovingHole", &mMovingHoleMode);
    ReadModeInt(this, "MovingHoleSpeed", &mMovingHoleSpeed, 0, 100);
    ReadModeBool(this, "Comboless", &mCombolessMode);
    ReadModeBool(this, "GapFree", &mGapFreeMode);
    ReadModeBool(this, "ChainCount", &mChainCountMode);
    ReadModeInt(this, "ChainBonusThreshold", &mChainBonusThreshold, 1, 20);
    ReadModeBool(this, "ChainBonusDisabled", &mChainBonusDisabled);
    ReadModeBool(this, "Bankrupt", &mBankruptMode);

    ReadModeBool(this, "ColorShift", &mColorShiftMode);
    ReadModeMilli(this, "ColorShiftMilli", &mColorShiftHz, 1.0f, 10.0f);
    ReadModeBool(this, "ColorShiftRandom", &mColorShiftRandom);
    for (int i = 0; i < MAX_BALL_COLORS; i++)
    {
        ReadModeInt(this, "ColorShiftMap", &mColorShiftMap[i], 0, MAX_BALL_COLORS - 1, i);
        ReadModeBool(this, "ColorShiftEnabled", &mColorShiftEnabled[i], i);
    }

    ReadModeBool(this, "Invisible", &mInvisibleMode);
    ReadModeMilli(this, "InvisibleDurationMilli", &mInvisibleDurationSec, 0.1f, 1000.0f);
    ReadModeMilli(this, "InvisibleIntervalMilli", &mInvisibleIntervalSec, 0.1f, 1000.0f);
    ReadModeInt(this, "InvisiblePercent", &mInvisiblePercent, 4, 100);

    ReadModeBool(this, "BaseMinimum", &mBaseMinimumMode);
    ReadModeBool(this, "AutoAdvance", &mAutoAdvanceMode);

    ReadModeBool(this, "KillerBall", &mKillerBallMode);
    ReadModeMilli(this, "KillerBallIntervalMilli", &mKillerBallIntervalSec, 0.1f, 1000.0f);
    ReadModeMilli(this, "KillerBallFlightMilli", &mKillerBallFlightSec, 0.1f, 1000.0f);

    ReadModeBool(this, "ShootSpeed", &mShootSpeedMode);
    ReadModeMilli(this, "ShootSpeedMilli", &mShootSpeedMultiplier, 0.1f, 5.0f);
    ReadModeBool(this, "ShootSpeedInstant", &mShootSpeedInstant);

    ReadModeBool(this, "MultiFrog", &mMultiFrogMode);
    ReadModeInt(this, "MultiFrogCount", &mMultiFrogCount, 1, 4);
    ReadModeBool(this, "NonStop", &mNonStopMode);
    ReadModeBool(this, "LevelSwap", &mLevelSwapMode);
    ReadModeInt(this, "LevelSwapIntervalSec", &mLevelSwapIntervalSec, 1, 60);
    ReadModeBool(this, "MissileStrike", &mMissileStrikeMode);
    ReadModeBool(this, "MultiGame", &mMultiGameMode);
    ReadModeInt(this, "MultiGameCount", &mMultiGameCount, 1, 4);
    ReadModeBool(this, "LockedAim", &mLockedAimMode);
    ReadModeInt(this, "LockedAimCount", &mLockedAimCount, 1, 6);
    ReadModeBool(this, "MiniGame", &mMiniGameMode);
    ReadModeInt(this, "MiniGamePercent", &mMiniGamePercent, 50, 100);
    NormalizeColorShiftMap(mColorShiftMap, mColorShiftEnabled);

    // Same derived state FinishModesDialog sets up.
    mMachineGunMode = false;
    mShootSpeedInstant = mShootSpeedMode && mShootSpeedInstant;
    mLightSpeedMode = mShootSpeedMode && mShootSpeedInstant;
    if (mMultiGameMode)
    {
        mLevelSwapMode = false;
        mMultiFrogMode = false;
    }
    gBallRadius = mMiniGameMode ? (kNormalBallRadius * mMiniGamePercent + 50) / 100 : kNormalBallRadius;
    RollRandomBannedColors();
}

void CircleShootApp::FinishColorsBanDialog(bool apply)
{
    ColorsBanDialog *colorsDialog = (ColorsBanDialog *)GetDialog(DialogType_ColorsBan);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (colorsDialog == NULL)
        return;

    if (apply)
    {
        bool banned[MAX_BALL_COLORS];
        colorsDialog->GetBannedColors(banned);

        if (modesDialog != NULL)
        {
            modesDialog->SetBannedColors(banned);
            modesDialog->SetColorsBanRandom(colorsDialog->GetRandom());
            modesDialog->SetColorsBanRandomCount(colorsDialog->GetRandomCount());
            modesDialog->SetColorsBanSelected(true);
        }
    }

    KillDialog(DialogType_ColorsBan);
}

void CircleShootApp::FinishUnpoweredDialog(bool apply)
{
    UnpoweredDialog *powerDialog = (UnpoweredDialog *)GetDialog(DialogType_Unpowered);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (powerDialog == NULL)
        return;

    if (apply)
    {
        bool disabled[PowerType_Max];
        powerDialog->GetDisabledPowerUps(disabled);

        if (modesDialog != NULL)
        {
            modesDialog->SetDisabledPowerUps(disabled);
            modesDialog->SetUnpoweredSelected(true);
        }
    }

    KillDialog(DialogType_Unpowered);
}

void CircleShootApp::FinishSonicDialog(bool apply)
{
    SonicDialog *sonicDialog = (SonicDialog *)GetDialog(DialogType_Sonic);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (sonicDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetChainSpeedMultiplier(sonicDialog->GetChainSpeedMultiplier());
            modesDialog->SetSonicSelected(true);
        }
    }

    KillDialog(DialogType_Sonic);
}

void CircleShootApp::FinishMovingHoleDialog(bool apply)
{
    MovingHoleDialog *holeDialog = (MovingHoleDialog *)GetDialog(DialogType_MovingHole);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (holeDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetMovingHoleSpeed(holeDialog->GetSpeed());
            modesDialog->SetMovingHoleSelected(true);
        }
    }

    KillDialog(DialogType_MovingHole);
}

void CircleShootApp::FinishChainCountDialog(bool apply)
{
    ChainCountDialog *chainDialog = (ChainCountDialog *)GetDialog(DialogType_ChainCount);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (chainDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetChainBonusThreshold(chainDialog->GetThreshold());
            modesDialog->SetChainBonusDisabled(chainDialog->GetDisableBonus());
            modesDialog->SetChainCountSelected(true);
        }
    }

    KillDialog(DialogType_ChainCount);
}

void CircleShootApp::FinishColorShiftDialog(bool apply)
{
    KillDialog(DialogType_ColorShiftTarget);

    ColorShiftDialog *shiftDialog = (ColorShiftDialog *)GetDialog(DialogType_ColorShift);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (shiftDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            int map[MAX_BALL_COLORS];
            bool enabled[MAX_BALL_COLORS];
            shiftDialog->GetColorMap(map);
            shiftDialog->GetEnabledColors(enabled);
            modesDialog->SetColorShiftHz(shiftDialog->GetHz());
            modesDialog->SetColorShiftMap(map);
            modesDialog->SetColorShiftEnabled(enabled);
            modesDialog->SetColorShiftRandom(shiftDialog->GetRandomMap());
            modesDialog->SetColorShiftSelected(true);
        }
    }

    KillDialog(DialogType_ColorShift);
}

void CircleShootApp::FinishInvisibleDialog(bool apply)
{
    InvisibleDialog *invisibleDialog = (InvisibleDialog *)GetDialog(DialogType_Invisible);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (invisibleDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetInvisibleDurationSec(invisibleDialog->GetDurationSec());
            modesDialog->SetInvisibleIntervalSec(invisibleDialog->GetIntervalSec());
            modesDialog->SetInvisiblePercent(invisibleDialog->GetPercent());
            modesDialog->SetInvisibleSelected(true);
        }
    }

    KillDialog(DialogType_Invisible);
}

void CircleShootApp::FinishKillerBallDialog(bool apply)
{
    KillerBallDialog *killerDialog = (KillerBallDialog *)GetDialog(DialogType_KillerBall);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (killerDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetKillerBallIntervalSec(killerDialog->GetIntervalSec());
            modesDialog->SetKillerBallFlightSec(killerDialog->GetFlightSec());
            modesDialog->SetKillerBallSelected(true);
        }
    }

    KillDialog(DialogType_KillerBall);
}

void CircleShootApp::FinishShootSpeedDialog(bool apply)
{
    ShootSpeedDialog *speedDialog = (ShootSpeedDialog *)GetDialog(DialogType_ShootSpeed);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (speedDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetShootSpeedMultiplier(speedDialog->GetMultiplier());
            modesDialog->SetShootSpeedInstant(speedDialog->GetInstant());
            modesDialog->SetShootSpeedSelected(true);
        }
    }

    KillDialog(DialogType_ShootSpeed);
}

void CircleShootApp::FinishMultiFrogDialog(bool apply)
{
    MultiFrogDialog *frogDialog = (MultiFrogDialog *)GetDialog(DialogType_MultiFrog);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (frogDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetMultiFrogCount(frogDialog->GetFrogCount());
            modesDialog->SetMultiFrogSelected(true);
        }
    }

    KillDialog(DialogType_MultiFrog);
}

void CircleShootApp::FinishMultiGameDialog(bool apply)
{
    MultiGameDialog *gameDialog = (MultiGameDialog *)GetDialog(DialogType_MultiGame);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (gameDialog == NULL)
        return;

    if (apply && modesDialog != NULL)
    {
        modesDialog->SetMultiGameCount(gameDialog->GetGameCount());
        modesDialog->SetMultiGameSelected(true);
    }

    KillDialog(DialogType_MultiGame);
}

void CircleShootApp::FinishLockedAimDialog(bool apply)
{
    LockedAimDialog *lockedDialog = (LockedAimDialog *)GetDialog(DialogType_LockedAim);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (lockedDialog == NULL)
        return;

    if (apply && modesDialog != NULL)
    {
        modesDialog->SetLockedAimCount(lockedDialog->GetPositionCount());
        modesDialog->SetLockedAimSelected(true);
    }

    KillDialog(DialogType_LockedAim);
}

void CircleShootApp::FinishMiniGameDialog(bool apply)
{
    MiniGameDialog *miniDialog = (MiniGameDialog *)GetDialog(DialogType_MiniGame);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (miniDialog == NULL)
        return;

    if (apply && modesDialog != NULL)
    {
        modesDialog->SetMiniGamePercent(miniDialog->GetSizePercent());
        modesDialog->SetMiniGameSelected(true);
    }

    KillDialog(DialogType_MiniGame);
}

void CircleShootApp::FinishLevelSwapDialog(bool apply)
{
    LevelSwapDialog *swapDialog = (LevelSwapDialog *)GetDialog(DialogType_LevelSwap);
    ModesDialog *modesDialog = (ModesDialog *)GetDialog(DialogType_Modes);
    if (swapDialog == NULL)
        return;

    if (apply)
    {
        if (modesDialog != NULL)
        {
            modesDialog->SetLevelSwapIntervalSec(swapDialog->GetIntervalSec());
            modesDialog->SetLevelSwapSelected(true);
        }
    }

    KillDialog(DialogType_LevelSwap);
}

void CircleShootApp::FinishColorShiftTargetDialog(bool apply)
{
    ColorShiftTargetDialog *targetDialog =
        (ColorShiftTargetDialog *)GetDialog(DialogType_ColorShiftTarget);
    ColorShiftDialog *shiftDialog = (ColorShiftDialog *)GetDialog(DialogType_ColorShift);
    if (targetDialog == NULL)
        return;

    int src = targetDialog->GetSrcColor();
    int dest = targetDialog->GetSelectedDest();
    KillDialog(DialogType_ColorShiftTarget);

    if (shiftDialog != NULL)
        shiftDialog->OnTargetPicked(src, dest, apply);
}

bool CircleShootApp::IsColorBanned(int theColor) const
{
    if (!mColorsBanMode || theColor < 0 || theColor >= MAX_BALL_COLORS)
        return false;

    if (mColorsBanRandom)
        return mActiveBannedColors[theColor];

    return mBannedColors[theColor];
}

void CircleShootApp::RollRandomBannedColors(int theNumColors)
{
    for (int i = 0; i < MAX_BALL_COLORS; i++)
        mActiveBannedColors[i] = false;

    if (!mColorsBanMode)
        return;

    if (!mColorsBanRandom)
    {
        for (int i = 0; i < MAX_BALL_COLORS; i++)
            mActiveBannedColors[i] = mBannedColors[i];
        return;
    }

    // Only ban colors that can actually appear on this level's chains.
    int poolSize = theNumColors;
    if (poolSize < 2)
        poolSize = 4;
    if (poolSize > MAX_BALL_COLORS)
        poolSize = MAX_BALL_COLORS;

    int count = mColorsBanRandomCount;
    if (count < 1)
        count = 1;
    if (count > 5)
        count = 5;
    if (count > poolSize - 1)
        count = poolSize - 1;
    if (count < 1)
        return;

    // Shuffle the in-level color pool and take the first `count`.
    int order[MAX_BALL_COLORS];
    for (int i = 0; i < poolSize; i++)
        order[i] = i;
    for (int i = poolSize - 1; i > 0; i--)
    {
        int j = Sexy::AppRand() % (i + 1);
        int tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }
    for (int i = 0; i < count; i++)
        mActiveBannedColors[order[i]] = true;
}

bool CircleShootApp::IsPowerUpDisabled(int thePowerType) const
{
    if (!mUnpoweredMode || thePowerType < 0 || thePowerType >= PowerType_Max)
        return false;

    return mDisabledPowerUps[thePowerType];
}

float CircleShootApp::GetChainSpeedMultiplier() const
{
    if (!mSonicMode)
        return 1.0f;

    return mChainSpeedMultiplier;
}

void CircleShootApp::FinishConfirmMainMenuDialog(bool mainMenu)
{
    KillDialog(DialogType_ConfirmMainMenu);
    if (mainMenu)
    {
        ShowMainMenu();
    }
}

bool CircleShootApp::CheckYesNoButton(int theButton)
{
    if ((theButton % 10000 - 2000) < 1000)
    {
        switch (theButton)
        {
        case 2000:
            FinishOptionsDialog(true);
            return true;
        case 2001:
            // DoCheckForUpdatesDialog();
            return true;
        case 2002:
        case 12002:
        case 22002:
            // FinishUpdateDialogs(theButton - 2000, true);
            return true;
        case 2007:
            FinishUserDialog(true);
            return true;
        case 2008:
            FinishCreateUserDialog(true);
            return true;
        case 2009:
            FinishRenameUserDialog(true);
            return true;
        case 2012:
            FinishConfirmDeleteUserDialog(true);
            return true;
        case 2013:
            FinishConfirmContinueDialog(true);
            return true;
        case 2014:
            FinishStatsDialog(true);
            return true;
        case 2015:
            FinishGetReadyDialog();
            return true;
        case 2016:
            FinishNextTempleDialog(true);
            return true;
        case 2017:
            // FinishRegisterDialog(true);
            return true;
        case 2020:
            FinishConfirmMainMenuDialog(true);
            return true;
        case 2021:
            FinishConfirmQuitDialog(true);
            return true;
        case 2022:
            // FinishNeedRegisterDialog(true);
            return true;
        case 2023:
            FinishModesDialog(true);
            return true;
        case 2024:
            FinishColorsBanDialog(true);
            return true;
        case 2025:
            FinishUnpoweredDialog(true);
            return true;
        case 2026:
            FinishSonicDialog(true);
            return true;
        case 2028:
            FinishMovingHoleDialog(true);
            return true;
        case 2030:
            FinishChainCountDialog(true);
            return true;
        case 2031:
            FinishColorShiftDialog(true);
            return true;
        case 2032:
            FinishColorShiftTargetDialog(true);
            return true;
        case 2033:
            FinishInvisibleDialog(true);
            return true;
        case 2034:
            FinishKillerBallDialog(true);
            return true;
        case 2035:
            FinishShootSpeedDialog(true);
            return true;
        case 2036:
            FinishMultiFrogDialog(true);
            return true;
        case 2037:
            FinishLevelSwapDialog(true);
            return true;
        case 2038:
            FinishMultiGameDialog(true);
            return true;
        case 2039:
            FinishLockedAimDialog(true);
            return true;
        case 2040:
            FinishMiniGameDialog(true);
            return true;
        default:
            KillDialog(theButton - 2000);
            return true;
        }
    }
    else if ((theButton % 10000 - 3000) < 1000)
    {
        switch (theButton)
        {
        case 3002:
        case 13002:
        case 23002:
            // FinishUpdateDialogs(theButton - 3000, true);
            return true;
        case 3007:
            FinishUserDialog(false);
            return true;
        case 3008:
            FinishCreateUserDialog(false);
            return true;
        case 3009:
            FinishRenameUserDialog(false);
            return true;
        case 3012:
            FinishConfirmDeleteUserDialog(false);
            return true;
        case 3013:
            FinishConfirmContinueDialog(false);
            return true;
        case 3014:
            FinishStatsDialog(false);
            return true;
        case 3016:
            FinishNextTempleDialog(false);
            return true;
        case 3017:
            // FinishRegisterDialog(false);
            return true;
        case 3020:
            FinishConfirmMainMenuDialog(false);
            return true;
        case 3021:
            FinishConfirmQuitDialog(false);
            return true;
        case 3022:
            // FinishNeedRegisterDialog(false);
            return true;
        case 3023:
            FinishModesDialog(false);
            return true;
        case 3024:
            FinishColorsBanDialog(false);
            return true;
        case 3025:
            FinishUnpoweredDialog(false);
            return true;
        case 3026:
            FinishSonicDialog(false);
            return true;
        case 3028:
            FinishMovingHoleDialog(false);
            return true;
        case 3030:
            FinishChainCountDialog(false);
            return true;
        case 3031:
            FinishColorShiftDialog(false);
            return true;
        case 3032:
            FinishColorShiftTargetDialog(false);
            return true;
        case 3033:
            FinishInvisibleDialog(false);
            return true;
        case 3034:
            FinishKillerBallDialog(false);
            return true;
        case 3035:
            FinishShootSpeedDialog(false);
            return true;
        case 3036:
            FinishMultiFrogDialog(false);
            return true;
        case 3038:
            FinishMultiGameDialog(false);
            return true;
        case 3039:
            FinishLockedAimDialog(false);
            return true;
        case 3040:
            FinishMiniGameDialog(false);
            return true;
        case 3037:
            FinishLevelSwapDialog(false);
            return true;
        default:
            KillDialog(theButton - 3000);
            return true;
        }
    }

    return false;
}

void CircleShootApp::ShowMainMenu()
{
    if (mPracticeScreen != NULL)
    {
        mWidgetMover->MoveWidget(mPracticeScreen, mPracticeScreen->mX, mPracticeScreen->mY, -mPracticeScreen->mWidth, mPracticeScreen->mY, true);
        mPracticeScreen = NULL;
    }

    if (mAdventureScreen != NULL)
    {
        mWidgetMover->MoveWidget(mAdventureScreen, mAdventureScreen->mX, mAdventureScreen->mY, -mAdventureScreen->mWidth, mAdventureScreen->mY, true);
        mAdventureScreen = NULL;
    }

    if (mMoreGamesScreen != NULL)
    {
        mWidgetMover->MoveWidget(mMoreGamesScreen, mMoreGamesScreen->mX, mMoreGamesScreen->mY, -mMoreGamesScreen->mWidth, mMoreGamesScreen->mY, true);
        mMoreGamesScreen = NULL;
    }

    FinishOptionsDialog(true);
    CleanupWidgets();

    mMainMenu = new MainMenu();
    mMainMenu->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mMainMenu);
    mWidgetManager->BringToBack(mMainMenu);
    mWidgetManager->SetFocus(mMainMenu);

    if (!mProfile)
    {
        DoCreateUserDialog();
    }

    PlaySong(28, true, 0.01);
    ClearUpdateBacklog();
}

void CircleShootApp::ShowAdventureScreen(bool fromMenu, bool revealTemple)
{
    mIsPractice = false;
    if (fromMenu && CheckSaveGame(true))
        return;

    MainMenu *aMainMenu = mMainMenu;
    mWidgetMover->DelayDeleteWidget(mMainMenu);
    mMainMenu = NULL;

    CleanupWidgets();

    mAdventureScreen = new AdventureScreen();
    mAdventureScreen->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mAdventureScreen);
    mWidgetManager->SetFocus(mAdventureScreen);

    if (revealTemple)
    {
        mAdventureScreen->RevealTemple(75, mProfile->mMaxStage / 3 + 1);
        mAdventureScreen->SetStartNextTempleOnRevel(true);
    }

    if (aMainMenu)
    {
        mWidgetMover->MoveWidget(mAdventureScreen, -mAdventureScreen->mWidth, 0, 0, 0, false);
    }

    PlaySong(32, true, 0.01);
    ClearUpdateBacklog();
}

void CircleShootApp::ShowPracticeScreen(bool fromMenu)
{
    mIsPractice = true;
    if (fromMenu && CheckSaveGame(true))
        return;

    MainMenu *aMainMenu = mMainMenu;
    mWidgetMover->DelayDeleteWidget(mMainMenu);
    mMainMenu = NULL;

    CleanupWidgets();

    mPracticeScreen = new PracticeScreen();
    mPracticeScreen->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mPracticeScreen);
    mWidgetManager->SetFocus(mPracticeScreen);

    if (aMainMenu)
    {
        mWidgetMover->MoveWidget(mPracticeScreen, -mPracticeScreen->mWidth, 0, 0, 0, false);
    }

    PlaySong(34, true, 0.01);
    ClearUpdateBacklog();
}

void CircleShootApp::ShowCreditsScreen(bool happyEnd)
{
    CleanupWidgets();
    mCreditsScreen = new CreditsScreen(happyEnd);
    mCreditsScreen->Resize(0, 0, mWidth, mHeight);
    mWidgetManager->AddWidget(mCreditsScreen);
    mWidgetManager->SetFocus(mCreditsScreen);
    PlaySong(0, true, 0.01);
}

void CircleShootApp::ShowMoreGamesScreen()
{
}

void CircleShootApp::EndHelpScreen()
{
    if (mHelpScreen)
    {
        mWidgetMover->SafeDeleteWidget(mHelpScreen);
        mHelpScreen = NULL;
    }

    if (mBoard)
    {
        mWidgetManager->SetFocus(mBoard);

        if (mBoard)
        {
            mBoard->Pause(false, true);
        }

        if (mBoard->IsSavedGame())
        {
            DoGetReadyDialog();
        }
    }
}

void CircleShootApp::ReturnToMainMenu()
{
    ShowMainMenu();
}