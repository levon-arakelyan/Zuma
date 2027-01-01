#ifndef __MINIGAMEDIALOG_H__
#define __MINIGAMEDIALOG_H__

#include "CircleDialog.h"
#include <SexyAppFramework/SliderListener.h>

namespace Sexy
{
    class WidgetManager;
    class Graphics;
    class Slider;

    class MiniGameDialog : public CircleDialog, SliderListener
    {
    public:
        MiniGameDialog(int initialPercent);
        virtual ~MiniGameDialog();

        virtual void Resize(int theX, int theY, int theWidth, int theHeight);
        virtual int GetPreferredHeight(int theWidth);

        virtual void AddedToManager(WidgetManager *theWidgetManager);
        virtual void RemovedFromManager(WidgetManager *theWidgetManager);

        virtual void SliderVal(int theId, double theVal);
        virtual void Draw(Graphics *g);

        int GetSizePercent() const { return mSizePercent; }

        Slider *mPercentSlider;
        int mSizePercent;

    private:
        void SetPercentFromSlider(double theVal);
        static int SnapPercent(float theValue);
        static double PercentToSlider(int thePercent);
    };
};

#endif
