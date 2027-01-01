#include "Zuma_Prefix.pch"

#include <SexyAppFramework/WidgetManager.h>
#include <SexyAppFramework/Slider.h>
#include <SexyAppFramework/Font.h>
#include <SexyAppFramework/Graphics.h>
#include <SexyAppFramework/DialogButton.h>
#include <SexyAppFramework/Common.h>

#include "CircleCommon.h"
#include "LockedAimDialog.h"
#include "ModeDefaults.h"
#include "Res.h"

#include <math.h>

using namespace Sexy;

namespace LockedAimDialogGraphics
{
    const char *const kTitle = "LOCKED AIM";
    const char *const kEmptyLines = "";
    const char *const kEmptyFooter = "";
    const char *const kApplyLabel = "Apply";
    const char *const kCancelLabel = "Cancel";

    const int kMinCount = 1;
    const int kMaxCount = 6;
    const int kDefaultCount = ModeDefaults::kLockedAimCount;
    const float kSliderSpan = (float)(kMaxCount - kMinCount);

    const int kSliderTopOffset = 40;
    const int kSliderHeight = 36;
    const int kLabelTopOffset = 10;
    const int kExtraPreferredHeight = 90;

    const int kCountSliderId = 0;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int LockedAimDialog::SnapCount(float theValue)
{
    int snapped = (int)floor(theValue + 0.5f);
    if (snapped < LockedAimDialogGraphics::kMinCount)
        snapped = LockedAimDialogGraphics::kMinCount;
    if (snapped > LockedAimDialogGraphics::kMaxCount)
        snapped = LockedAimDialogGraphics::kMaxCount;
    return snapped;
}

double LockedAimDialog::CountToSlider(int theCount)
{
    return (theCount - LockedAimDialogGraphics::kMinCount) /
           LockedAimDialogGraphics::kSliderSpan;
}

LockedAimDialog::LockedAimDialog(int initialCount)
    : CircleDialog(Sexy::IMAGE_DIALOG_BACK, Sexy::IMAGE_DIALOG_BUTTON,
                   DialogType_LockedAim, true,
                   LockedAimDialogGraphics::kTitle,
                   LockedAimDialogGraphics::kEmptyLines,
                   LockedAimDialogGraphics::kEmptyFooter,
                   Dialog::BUTTONS_OK_CANCEL, false)
{
    if (initialCount < LockedAimDialogGraphics::kMinCount ||
        initialCount > LockedAimDialogGraphics::kMaxCount)
        initialCount = LockedAimDialogGraphics::kDefaultCount;

    mPositionCount = SnapCount((float)initialCount);

    mCountSlider = new Slider(Sexy::IMAGE_SLIDER_TRACK, Sexy::IMAGE_SLIDER_THUMB,
                              LockedAimDialogGraphics::kCountSliderId, this);
    mCountSlider->SetValue(CountToSlider(mPositionCount));

    mYesButton->mLabel = LockedAimDialogGraphics::kApplyLabel;
    mNoButton->mLabel = LockedAimDialogGraphics::kCancelLabel;
}

LockedAimDialog::~LockedAimDialog()
{
    delete mCountSlider;
}

void LockedAimDialog::SetCountFromSlider(double theVal)
{
    float count = LockedAimDialogGraphics::kMinCount +
                  (float)theVal * LockedAimDialogGraphics::kSliderSpan;
    mPositionCount = SnapCount(count);

    double snappedVal = CountToSlider(mPositionCount);
    if (fabs(snappedVal - theVal) > 0.0001)
        mCountSlider->SetValue(snappedVal);
}

void LockedAimDialog::Resize(int theX, int theY, int theWidth, int theHeight)
{
    CircleDialog::Resize(theX, theY, theWidth, theHeight);

    mCountSlider->Resize(GetLeft(), GetTop() + LockedAimDialogGraphics::kSliderTopOffset,
                         GetWidth(), LockedAimDialogGraphics::kSliderHeight);
}

int LockedAimDialog::GetPreferredHeight(int theWidth)
{
    return CircleDialog::GetPreferredHeight(theWidth) + LockedAimDialogGraphics::kExtraPreferredHeight;
}

void LockedAimDialog::AddedToManager(WidgetManager *theWidgetManager)
{
    CircleDialog::AddedToManager(theWidgetManager);
    theWidgetManager->AddWidget(mCountSlider);
}

void LockedAimDialog::RemovedFromManager(WidgetManager *theWidgetManager)
{
    CircleDialog::RemovedFromManager(theWidgetManager);
    theWidgetManager->RemoveWidget(mCountSlider);
}

void LockedAimDialog::SliderVal(int theId, double theVal)
{
    if (theId == LockedAimDialogGraphics::kCountSliderId)
    {
        SetCountFromSlider(theVal);
        MarkDirty();
    }
}

void LockedAimDialog::Draw(Graphics *g)
{
    CircleDialog::Draw(g);

    g->SetFont(FONT_DIALOG);
    g->SetColor(mColors[COLOR_LINES]);

    int labelX = GetLeft() - mX;
    int labelY = GetTop() - mY + LockedAimDialogGraphics::kLabelTopOffset + FONT_DIALOG->GetAscent();
    g->DrawString(Sexy::StrFormat("Positions: %d", mPositionCount), labelX, labelY);
}
