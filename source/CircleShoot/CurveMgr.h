#ifndef __CURVEMGR_H__
#define __CURVEMGR_H__

#include <SexyAppFramework/Common.h>

#include "CircleCommon.h"

#include <list>

extern int gBoardColor;
extern int gCurveColor;

namespace Sexy
{

	///////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////
	class CircleShootApp;
	class WayPointMgr;
	class Gun;
	class Ball;
	class Bullet;
	class LevelDesc;
	class CurveDesc;
	class Board;
	class Graphics;
	class SpriteMgr;
	class CurveDrawer;
	class SexyVector3;
	class ParticleMgr;
	class DataSync;

	typedef std::list<Ball *> BallList;
	typedef std::list<Bullet *> BulletList;

	///////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////
	class BallDrawer
	{
	public:
		int mNumBalls[MAX_PRIORITY];
		int mNumShadows[MAX_PRIORITY];

		Ball *mBalls[MAX_PRIORITY][1024];
		Ball *mShadows[MAX_PRIORITY][1024];

		void Reset();
		void AddBall(Ball *theBall, int thePriority);
		void AddShadow(Ball *theBall, int thePriority);

		void Draw(Graphics *g, SpriteMgr *theSpriteMgr, ParticleMgr *theParticleMgr);
	};

	///////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////
	class CurveMgr
	{
	protected:
		CircleShootApp *mApp;
		Board *mBoard;
		WayPointMgr *mWayPointMgr;
		LevelDesc *mLevelDesc;
		CurveDesc *mCurveDesc;
		SpriteMgr *mSpriteMgr;
		int mCurveNum;

		BulletList mBulletList;
		BallList mBallList;
		BallList mPendingBalls;
		int mLastPowerUpFrame[PowerType_Max];

		int mStopTime;
		int mSlowCount;
		int mBackwardCount;
		int mTotalBalls;
		float mAdvanceSpeed;
		int mFirstChainEnd;
		bool mFirstBallMovedBackwards;
		bool mHaveSets;
		int mDangerPoint;
		int mEffectiveEndPoint;
		float mEffectiveEndPointF;
		float mHoleRotationOffset;
		bool mHoleCaughtLead;
		int mPathLightEndFrame;
		int mLastClearedBallPoint;
		bool mHadPowerUp;
		bool mStopAddingBalls;
		bool mInDanger;
		// Colors ban: a banned-color match was made. Acted on by the board's
		// end-of-update loss check, never mid-update.
		bool mBannedMatchLoss;
		unsigned int mLastPathShowTick;

		void DeleteBullet(Bullet *theBullet);
		void DeleteBall(Ball *theBall);

		void SetFarthestBall(int thePoint);
		int GetNumInARow(Ball *theBall, int theColor, Ball **theNextEnd = NULL, Ball **thePrevEnd = NULL);
		bool CheckSet(Ball *theBall);
		void DoScoring(Ball *theBall, int theNumBalls, int theComboCount, int theGapBonus, int theNumGaps);

		int GetNumPendingSingles(int theNumGroups);
		void AddPendingBall();
		void AddBall();
		void UpdateBallRotation();
		void AdvanceBalls();
		void AdvanceBackwardBalls();
		void UpdateSuckingBalls();
		void UpdateSets();
		void UpdatePowerUps();
		void RemoveBallsAtFront();
		void AdvanceMergingBullet(BulletList::iterator &theBulletItr);
		void AdvanceBullets();
		void StartClearCount(Ball *theBall);
		void ActivateBomb(Ball *theBall, float theScale = 1.0f);
		void ClearPendingSucks(Ball *theEndBall);

		void RollBallsIn();
		int GetEffectiveEndPoint() const;
		void RecalcDangerPoint();
		float GetHoleFacingRotation(int thePoint) const;
		void UpdateHoleAtEffectiveEnd();
		void UpdateMovingHole();
		int GetMovingHoleMinEnd() const;
		int GetMovingHoleStepSize() const;

	public:
		CurveMgr(Board *theBoard);
		virtual ~CurveMgr();

		void SetLosing();
		void SetupLevel(LevelDesc *theDesc, SpriteMgr *theSpriteMgr, int theCurveNum, MirrorType theMirror = MirrorType_None);
		void SetupLevelDesc(LevelDesc *theDesc);
		void StartLevel();

		void UpdatePlaying();
		void UpdateLosing();

		void DrawBalls(BallDrawer &theDrawer);
		void DrawBallsInTunnel(Graphics *g, bool drawInTunnel);
		bool CheckCollision(Bullet *theBullet);
		bool CheckGapShot(Bullet *theBullet);

		int GetRandomPendingBallColor(int theMaxNumBalls);
		bool HasPendingBallOfType(int theType, int theMaxNumBalls);
		bool IsLosing();
		bool IsWinning();
		bool CanRestart();
		bool CanFire();
		bool IsInDanger() { return mInDanger; }
		bool HasBannedMatchLoss() const { return mBannedMatchLoss; }
		bool HasHoleCaughtLeadBall() const;

		Ball *CheckBallIntersection(const SexyVector3 &p1, const SexyVector3 &v1, float &t);

		// Missile strike: first ball the bomb shot touches (not in a tunnel, not being cleared).
		Ball *FindShootableBallTouching(Bullet *theBullet);
		// Bomb blast centered on theBall; theScale multiplies the blast reach.
		void ActivateScaledBomb(Ball *theBall, float theScale) { ActivateBomb(theBall, theScale); }
		void ClearBallsInBlast(Ball *theCenter, float theScale);
		static int GetBlastPad(Ball *theCenter, float theScale);

		void ActivatePower(Ball *theBall);

		// Keep balls, gaps, and power-ups. Move them onto the path just loaded.
		void ShiftChainToLoadedPath();
		// Moving hole: how far along the path the hole is (0 = start, 1 = end),
		// so Level swap can put it at the same place on the new path.
		float GetMovingHoleFraction() const;
		void SetMovingHoleFraction(float theFraction);
		void SetHoleOnLeadBall();
		// Re-space a chain saved with another ball radius to the current one.
		void RespaceChain(int theOldRadius);

		void DrawCurve(CurveDrawer &theDrawer);
		void DrawTunnel(CurveDrawer &theDrawer);
		void DrawBaseMinimumOverlays(Graphics *g);
		void DeleteBalls();
		void GetPoint(int thePoint, int &x, int &y, int &pri);
		int GetCurveLength();
		int GetTotalBalls();
		void SetStopAddingBalls(bool stop);
		void DoEndlessZumaEffect();
		void DetonateBalls();
		int GetFarthestBallPercent();
		int GetLastClearedBallPoint() { return mLastClearedBallPoint; }
		int DrawPathSparkles(int theStartPoint, int theStagger, bool addSound);
		int DrawEndLevelBonus(int theStagger);
		bool HasReachedCruisingSpeed();
		void AddPowerUp(PowerType thePower);
		void ApplyColorShift(const int theMap[MAX_BALL_COLORS]);
		int GetNumColors(); // colors this path's balls are drawn from (0..n-1)
		CurveDesc *GetCurveDesc() { return mCurveDesc; } // this path's own level data
		void ApplyInvisible(int theFrames, int thePercent);
		Bullet *LaunchKillerBall(float theFlightSec, float theFrogX, float theFrogY);

		void SyncState(DataSync &theSync);
		void RestoreMovingHoleAfterLoad();
	};

} // namespace Sexy

#endif