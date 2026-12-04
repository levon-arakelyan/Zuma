#ifndef __LOCKEDAIMDIALOG_H__
#define __LOCKEDAIMDIALOG_H__

#include "CircleDialog.h"
#include <SexyAppFramework/SliderListener.h>

namespace Sexy
{
    class WidgetManager;
    class Graphics;
    class Slider;

    class LockedAimDialog : public CircleDialog, SliderListener
    {
    public:
        LockedAimDialog(int initialCount);
        virtual ~LockedAimDialog();

        virtual void Resize(int theX, int theY, int theWidth, int theHeight);
        virtual int GetPreferredHeight(int theWidth);

        virtual void AddedToManager(WidgetManager *theWidgetManager);
        virtual void RemovedFromManager(WidgetManager *theWidgetManager);

        virtual void SliderVal(int theId, double theVal);
        virtual void Draw(Graphics *g);

        int GetPositionCount() const { return mPositionCount; }

        Slider *mCountSlider;
        int mPositionCount;

    private:
        void SetCountFromSlider(double theVal);
        static int SnapCount(float theValue);
        static double CountToSlider(int theCount);
    };
};

#endif
