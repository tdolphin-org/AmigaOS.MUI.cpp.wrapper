//
//  AmigaOS MUI C++ wrapper
//
//  Advanced Example
//
//  (c) 2022-2026 TDolphin
//

#include "HardwareList.hpp"

#include "MUI/Notifier/Notifier.hpp"

const char *hardwareItems[] = { "Amiga 1000", "Amiga 500", "Amiga 2000", "Amiga 3000", "Amiga 600", "Amiga 1200", "Amiga 4000", nullptr };

namespace Components
{
    HardwareList::HardwareList(MUI::Text &listActionText)
      : mListActionTextRef(listActionText)
      , mComponent(MCC::ActionListBuilder().tagFrame(MUI::Frame::ReadList).tagSourceArray(hardwareItems).tagWeight(50).object(*this))
    {
        mComponent.InsertSingleBottom("Walker");
    }

    unsigned long HardwareList::OnActiveEntry()
    {
        mListActionTextRef.setContents("item selected: " + std::to_string(mComponent.getActive()) + " of " + std::to_string(mComponent.getEntries()));
        return 0;
    }

#ifdef MUIA_List_DoubleClick
    unsigned long HardwareList::OnDoubleClickEntry()
    {
        mListActionTextRef.setContents("item double clicked: " + std::to_string(mComponent.getActive()) + " of " + std::to_string(mComponent.getEntries()));
        return 0;
    }
#endif
}
