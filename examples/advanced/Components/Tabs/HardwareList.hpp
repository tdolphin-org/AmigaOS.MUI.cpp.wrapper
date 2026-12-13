//
//  AmigaOS MUI C++ wrapper
//
//  Advanced Example
//
//  (c) 2022-2026 TDolphin
//

#pragma once

#include "Components/Core/Root.hpp"
#include "Components/MCC/ActionList.hpp"
#include "MUI/List.hpp"
#include "MUI/Text.hpp"

namespace Components
{
    class HardwareList : public Root<MUI::List>, public MCC::ActionListDispatcher
    {
        // reference to text object that shows action for selected list item
        MUI::Text &mListActionTextRef;

        MUI::List mComponent;

      public:
        HardwareList(MUI::Text &listActionText);

      protected:
        // implements pure virtual MCC::ActionListDispatcher
        unsigned long OnActiveEntry() override;
#ifdef MUIA_List_DoubleClick
        unsigned long OnDoubleClickEntry() override;
#endif

      protected:
        MUI::List &muiRoot() const
        {
            return (MUI::List &)mComponent;
        }
    };
}
