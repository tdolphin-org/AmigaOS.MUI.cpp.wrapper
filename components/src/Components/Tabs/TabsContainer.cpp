//
//  AmigaOS MUI C++ wrapper
//
//  Components
//
//  (c) 2022-2026 TDolphin
//

#include "TabsContainer.hpp"

#include "MUI/Text.hpp"

namespace Components
{
    TabsContainer::TabsContainer(const std::vector<std::pair<std::string, MUI::Area &>> &tabs)
#if defined(MUIC_Title) && !defined(__AROS__)
      : mTabsTitle(MUI::TitleBuilder().object())
      , mComponent(MUI::GroupBuilder()
                       .tagCycleChain()
                       .tagChild(mTabsTitle)
#ifdef __MORPHOS__
                       .tagPageMode()
                       .tagBackground(MUI::ImageOrBackground::RegisterBack)
                       .tagFrame(MUI::Frame::Register)
#endif
                       .object())
#else
      : mPageTitles()
      , mpPageTitlesArray(new const char *[tabs.size() + 1])
      , mComponent(MUI::RegisterBuilder()
                       .tagTitles([&]() {
                           unsigned int index = 0;
                           mPageTitles.reserve(tabs.size());
                           for (const auto &tab : tabs)
                           {
                               mPageTitles.emplace_back(tab.first);
                               mpPageTitlesArray[index++] = mPageTitles.back().c_str();
                           }
                           mpPageTitlesArray[index] = nullptr;
                           return mpPageTitlesArray;
                       }())
                       .object())
#endif
    {
#if defined(MUIC_Title) && !defined(__AROS__)
        for (auto &tab : tabs)
            mTabsTitle.AddTail(MUI::TextBuilder().tagContents(tab.first).object());
        for (auto &tab : tabs)
        {
#ifdef MUIM_Group_AddTail
            mComponent.AddTail(tab.second);
#else
            mComponent.AddMember(tab.second);
#endif
        }
#else
        for (auto &tab : tabs)
        {
#ifdef MUIM_Group_AddTail
            mComponent.AddTail(tab.second);
#else
            mComponent.AddMember(tab.second);
#endif
        }
#endif
    }

    TabsContainer::~TabsContainer()
    {
#ifndef MUIC_Title
        delete[] mpPageTitlesArray;
#endif
    }
}
