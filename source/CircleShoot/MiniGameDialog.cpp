#include "Zuma_Prefix.pch"

#include <SexyAppFramework/WidgetManager.h>
#include <SexyAppFramework/Slider.h>
#include <SexyAppFramework/Font.h>
#include <SexyAppFramework/Graphics.h>
#include <SexyAppFramework/DialogButton.h>
#include <SexyAppFramework/Common.h>

#include "CircleCommon.h"
#include "MiniGameDialog.h"
#include "ModeDefaults.h"
#include "Res.h"

#include <math.h>

using namespace Sexy;

namespace MiniGameDialogGraphics
{
    const char *const kTitle = "MINI-GAME";
    const char *const kEmptyLines = "";
    const char *const kEmptyFooter = "";
    const char *const kApplyLabel = "Apply";
    const char *const kCancelLabel = "Cancel";

    const int kMinPercent = 50;
    const int kMaxPercent = 100;
    const int kDefaultPercent = ModeDefaults::kMiniGamePercent;
    const int kPercentStep = 10;
    const float kSliderSpan = (float)(kMaxPercent - kMinPercent);

    const int kSliderTopOffset = 40;
    const int kSliderHeight = 36;
    const int kLabelTopOffset = 10;
    const int kExtraPreferredHeight = 90;

    const int kPercentSliderId = 0;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int MiniGameDialog::SnapPercent(float theValue)
{
    int snapped = (int)floor(theValue / MiniGameDialogGraphics::kPercentStep + 0.5f) *
                  MiniGameDialogGraphics::kPercentStep;
    if (snapped < MiniGameDialogGraphics::kMinPercent)
        snapped = MiniGameDialogGraphics::kMinPercent;
    if (snapped > MiniGameDialogGraphics::kMaxPercent)
        snapped = MiniGameDialogGraphics::kMaxPercent;
    return snapped;
}

double MiniGameDialog::PercentToSlider(int thePercent)
{
    return (thePercent - MiniGameDialogGraphics::kMinPercent) /
           MiniGameDialogGraphics::kSliderSpan;
}

MiniGameDialog::MiniGameDialog(int initialPercent)
    : CircleDialog(Sexy::IMAGE_DIALOG_BACK, Sexy::IMAGE_DIALOG_BUTTON,
                   DialogType_MiniGame, true,
                   MiniGameDialogGraphics::kTitle,
                   MiniGameDialogGraphics::kEmptyLines,
                   MiniGameDialogGraphics::kEmptyFooter,
                   Dialog::BUTTONS_OK_CANCEL, false)
{
    if (initialPercent < MiniGameDialogGraphics::kMinPercent ||
        initialPercent > MiniGameDialogGraphics::kMaxPercent)
        initialPercent = MiniGameDialogGraphics::kDefaultPercent;

    mSizePercent = SnapPercent((float)initialPercent);

    mPercentSlider = new Slider(Sexy::IMAGE_SLIDER_TRACK, Sexy::IMAGE_SLIDER_THUMB,
                              MiniGameDialogGraphics::kPercentSliderId, this);
    mPercentSlider->SetValue(PercentToSlider(mSizePercent));

    mYesButton->mLabel = MiniGameDialogGraphics::kApplyLabel;
    mNoButton->mLabel = MiniGameDialogGraphics::kCancelLabel;
}

MiniGameDialog::~MiniGameDialog()
{
    delete mPercentSlider;
}

void MiniGameDialog::SetPercentFromSlider(double theVal)
{
    float percent = MiniGameDialogGraphics::kMinPercent +
                  (float)theVal * MiniGameDialogGraphics::kSliderSpan;
    mSizePercent = SnapPercent(percent);

    double snappedVal = PercentToSlider(mSizePercent);
    if (fabs(snappedVal - theVal) > 0.0001)
        mPercentSlider->SetValue(snappedVal);
}

void MiniGameDialog::Resize(int theX, int theY, int theWidth, int theHeight)
{
    CircleDialog::Resize(theX, theY, theWidth, theHeight);

    mPercentSlider->Resize(GetLeft(), GetTop() + MiniGameDialogGraphics::kSliderTopOffset,
                         GetWidth(), MiniGameDialogGraphics::kSliderHeight);
}

int MiniGameDialog::GetPreferredHeight(int theWidth)
{
    return CircleDialog::GetPreferredHeight(theWidth) + MiniGameDialogGraphics::kExtraPreferredHeight;
}

void MiniGameDialog::AddedToManager(WidgetManager *theWidgetManager)
{
    CircleDialog::AddedToManager(theWidgetManager);
    theWidgetManager->AddWidget(mPercentSlider);
}

void MiniGameDialog::RemovedFromManager(WidgetManager *theWidgetManager)
{
    CircleDialog::RemovedFromManager(theWidgetManager);
    theWidgetManager->RemoveWidget(mPercentSlider);
}

void MiniGameDialog::SliderVal(int theId, double theVal)
{
    if (theId == MiniGameDialogGraphics::kPercentSliderId)
    {
        SetPercentFromSlider(theVal);
        MarkDirty();
    }
}

void MiniGameDialog::Draw(Graphics *g)
{
    CircleDialog::Draw(g);

    g->SetFont(FONT_DIALOG);
    g->SetColor(mColors[COLOR_LINES]);

    int labelX = GetLeft() - mX;
    int labelY = GetTop() - mY + MiniGameDialogGraphics::kLabelTopOffset + FONT_DIALOG->GetAscent();
    g->DrawString(Sexy::StrFormat("Ball size: %d%%", mSizePercent), labelX, labelY);
}
