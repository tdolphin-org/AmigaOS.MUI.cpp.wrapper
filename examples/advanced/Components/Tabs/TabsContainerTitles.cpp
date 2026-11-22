//
//  AmigaOS MUI C++ wrapper
//
//  Advanced Example
//
//  (c) 2022-2026 TDolphin
//

#include "TabsContainerTitles.hpp"

#include "MUI/Core/MUICompileConfig.hpp"
#include "MUI/Text.hpp"

namespace Components
{
    TabsContainerTitles::TabsContainerTitles(const std::vector<std::pair<std::string, MUI::Area &>> &tabs)
#if defined(MUIC_Title) && !defined(__AROS__)
      : mTabsTitle(MUI::TitleBuilder()
#ifdef MUIA_Title_Closable
                       .tagClosable(true)
#endif
#ifdef MUIA_Title_Newable
                       .tagNewable(true)
#endif
                       .object())
#else
      : mTitleNotSupportedText(MUI::TextBuilder().tagContents("MUI::Title not supported by this MUI version").object())
#endif
      , mComponent(MUI::GroupBuilder()
                       .tagCycleChain()
#if defined(MUIC_Title) && !defined(__AROS__)
                       .tagChild(mTabsTitle)
#else
                       .tagChild(mTitleNotSupportedText)
#endif
#ifdef __MORPHOS__
                       .tagPageMode()
                       .tagBackground(MUI::ImageOrBackground::RegisterBack)
                       .tagFrame(MUI::Frame::Register)
#endif
                       .object())
    {
#if defined(MUIC_Title) && !defined(__AROS__)
        for (auto &tab : tabs)
            mTabsTitle.AddTail(MUI::TextBuilder().tagContents(tab.first).object());
#endif
        for (auto &tab : tabs)
        {
#ifdef MUIM_Group_AddTail
            mComponent.AddTail(tab.second);
#else
            mComponent.AddMember(tab.second);
#endif
        }
    }
}
