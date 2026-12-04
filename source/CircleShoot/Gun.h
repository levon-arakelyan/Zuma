#ifndef __GUN_H__
#define __GUN_H__

#include "CircleCommon.h"
#include <list>

namespace Sexy
{

void GunDeleteGlobals();

class Bullet;
class DataSync;
class Graphics;
class Image;
class MemoryImage;

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
enum GunState
{
	GunState_Normal,
	GunState_Firing,
	GunState_Reloading
};

class Gun
{
protected:
	float mAngle;
	int mCenterX, mCenterY;
	int mRecoilX1, mRecoilY1;
	int mRecoilX2, mRecoilY2;
	int mRecoilCount;
	int mWidth, mHeight;
	Bullet *mBullet;
	Bullet *mNextBullet;
	std::list<Bullet *> mPendingFired;

	GunState mState;
	float mStatePercent;
	int mBlinkCount;
	bool mWink;

	float mFireVel;
	bool mShowNextBall;

	MemoryImage *mCachedGunImage;
	float mCachedGunAngle;

	void CalcAngle();
	void ForceFinishShot();

public:
	Gun();
	virtual ~Gun();

	void SyncState(DataSync &theSync);

	void SetFireSpeed(float theSpeed) { mFireVel = theSpeed; }

	bool NeedsReload();

	void DeleteBullet();

	void Reload(int theType, bool delay = false, PowerType thePower = PowerType_None);
	void SetAngle(float theAngle);
	void Draw(Graphics *g);
	void DrawShadow(Graphics *g);
	void ToggleShowNextBall() { mShowNextBall = !mShowNextBall; }

	int GetCenterX() { return mCenterX; }
	int GetCenterY() { return mCenterY; }
	int GetWidth() { return mWidth; }
	int GetHeight() { return mHeight; }
	Bullet* GetBullet() { return mBullet; }
	Bullet* GetNextBullet() { return mNextBullet; }
	bool StartFire(bool recoil = true);
	Bullet* GetFiredBullet();

	void SetPos(int theX, int theY);
	void SetSize(int theWidth, int theHeight);
	float GetAngle() { return mAngle; }
	float GetCachedGunAngle() { return mCachedGunAngle; }
	bool IsFiring() { return mState == GunState_Firing; }

	void Update();
	void SwapBullets(bool playSound = true);
	void EmptyBullets();
	void CreateCachedGunImage();
	void DrawCachedGunImage(Graphics *g, float theZoom);
	void SetBulletType(int theType);
	void SetNextBulletType(int theType);
	void DoBlink(bool wink = false);

	// Append-only: extra chamber shots for Multi-frog (same layout-stability rule as app modes).
	enum { kMaxExtraFrogShots = 5 };
	Bullet *mExtraBullets[kMaxExtraFrogShots];
	int mExtraBulletCount;
	void ClearExtraBullets();
	void ReleaseExtraBullets();
	Bullet *CreateRotatedBullet(Bullet *theSrc, float theAngleDelta);

	// Locked Aim mode: the frog faces one of mLockedCount evenly spaced
	// positions (0 = straight up, counted counter-clockwise).
	enum { kLockedTurnTicks = 30 }; // 0.3 s per turn
	int mLockedCount;
	int mLockedIndex;   // not wrapped while a turn is running
	float mLockedFrom;  // angle the running turn started at
	int mLockedTicks;   // ticks left in the running turn, 0 = not turning
	void ResetLockedAim();
	void SetLockedCount(int theCount);
	void TurnLocked(int theDirection); // +1 = left (counter-clockwise), -1 = right
	void UpdateLockedTurn();
	void FinishLockedTurn();
	float GetLockedAngle() const;

	void DrawFrogLayers(Graphics *g, float theAngle, int theCX, int theCY, bool hasChamber, bool applyWink, bool drawBase = true, bool drawCover = true);
};
void GunDeleteGlobals();

}

#endif