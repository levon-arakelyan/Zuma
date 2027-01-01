#ifndef __MODEDEFAULTS_H__
#define __MODEDEFAULTS_H__

// Default settings for every mode in the Modes dialog. Used for a fresh
// install (nothing saved yet), by "Reset to defaults", and as the fallback
// when a saved value is out of range. Every mode itself starts switched off.
namespace Sexy
{
    namespace ModeDefaults
    {
        // Colors ban: one random color banned each round.
        const bool kColorsBanRandom = true;
        const int kColorsBanRandomCount = 1;
        const bool kBannedColor = false;

        // Unpowered: every power-up disabled.
        const bool kDisabledPowerUp = true;

        // Sonic speed.
        const float kChainSpeedMultiplier = 2.0f;

        // Moving hole: 0 = steady, 100 = ultra fast.
        const int kMovingHoleSpeed = 20;

        // Chain count: clears in a row before the chain bonus starts.
        const int kChainBonusThreshold = 3;
        const bool kChainBonusDisabled = false;

        // Color shift: each color turns into the next one when not random.
        const float kColorShiftSec = 3.0f;
        const bool kColorShiftRandom = true;
        const bool kColorShiftEnabled = true;

        // Invisible.
        const float kInvisibleDurationSec = 3.0f;
        const float kInvisibleIntervalSec = 5.0f;
        const int kInvisiblePercent = 50;

        // Killer Ball.
        const float kKillerBallIntervalSec = 10.0f;
        const float kKillerBallFlightSec = 5.0f;

        // Shoot speed.
        const float kShootSpeedMultiplier = 2.0f;
        const bool kShootSpeedInstant = false;

        const int kMultiFrogCount = 2;
        const int kLevelSwapIntervalSec = 5;
        const int kMultiGameCount = 2;
        const int kLockedAimCount = 4;
        const int kMiniGamePercent = 70;
    }
}

#endif
