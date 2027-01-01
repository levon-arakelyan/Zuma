#ifndef __MODINFO_H__
#define __MODINFO_H__

// Identity of this build. Bump kModVersion for each release (the release
// script reads it from here).
namespace Sexy
{
    namespace ModInfo
    {
        const char *const kModName = "Zuma Gamemodes";
        const char *const kModVersion = "1.0";

        // Settings live in HKCU\Software\<key>. Separate from the original game
        // so both can be installed side by side.
        const char *const kRegKey = "ZumaGamemodes";
        // Copied from once, on the first launch, if the mod has no settings yet.
        const char *const kOriginalRegKey = "PopCap\\Zuma";
    }
}

#endif
