//
//  AmigaOS MUI C++ wrapper
//
//  Advanced Example
//
//  (c) 2022-2026 TDolphin
//

#include "AppWindow.hpp"

#include "MUI/Core/MakeObject.hpp"
#include "MUI/Group.hpp"
#include "MUI/Notifier/Notifier.hpp"
#include "MUI/Text.hpp"

namespace Components
{
    static std::string ScreenTitle = "Advanced Example of usage MUI C++ wrapper"
    #if defined(__MORPHOS__)
                              " (compiled for MorphOS/AROS)";
    #elif defined(__AROS__)
                              " (compiled for AROS)";
    #else
                              " (compiled for AmigaOS)";
    #endif

    AppWindow::AppWindow()
      : mCloseButton(MUI::MakeObject::SimpleButton("_Quit Application"))
      , mContent()
      , mInfoText(MUI::TextBuilder()
                      .tagFrame(MUI::Frame::String)
                      .tagSetMin(false)
#ifdef MUIA_Text_Shorten_ElideRight
                      .tagShorten(MUI::Text_Shorten::ElideRight)
#endif
                      .object())
      , mComponent(MUI::WindowBuilder()
                       .tagTitle("Window Title")
                       .tagScreenTitle(ScreenTitle)
                       .tagID("MAIN")
                       .tagWidth(600)
                       .tagHeight(240)
                       .tagAltWidth(1024)
                       .tagAltHeight(600)
                       .tagRootObject(
                           MUI::GroupBuilder()
                               .tagChild(MUI::TextBuilder()
                                             .tagShortHelp("some help text")
                                             .tagContents(MUIX_C "some centered text in MUI::Text\n\n" MUIX_PH " (c) 2022-2026 TDolphin")
                                             .object())
                               .tagChild(mCloseButton)
                               .tagChild(mInfoText)
                               .tagChild(mContent)
                               .tagChild(MUI::GroupBuilder()
                                             .horizontal()
                                             .tagChild(MUI::MakeObject::SimpleButton("_Left Button"))
                                             .tagChild(MUI::MakeObject::HVSpace())
                                             .tagChild(MUI::MakeObject::SimpleButton("_Right Button"))
                                             .object())
                               .object())
                       .tagMenustrip(mMainMenu)
                       .object())
    {
        mCloseButton.setCycleChain();
        mInfoText.setContents(
            "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. "
            "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure "
            "dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non "
            "proident, sunt in culpa qui officia deserunt mollit anim id est laborum.");
    }

    void AppWindow::RegisterEvents()
    {
        MUI::Notifier::from(MUI::Area(mCloseButton)).onPressed(false).notifyApplication().returnIDQuit();
    }
}
