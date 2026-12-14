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
#include "MUI/Group.hpp"
#include "MUI/Listview.hpp"

namespace Components
{
    class BoardsList : public Root<MUI::Listview>, public MCC::ActionListDispatcher
    {
        MUI::List mList;

        MUI::Listview mComponent;

      public:
        BoardsList();

        unsigned long OnActiveEntry() override;
#ifdef MUIA_List_DoubleClick
        unsigned long OnDoubleClickEntry() override;
#endif

        MCC::DispatchMethodResult OnConstructEntry(struct MUIP_List_Construct *msg) override;
        MCC::DispatchMethodResult OnDestructEntry(struct MUIP_List_Destruct *msg) override;
        MCC::DispatchMethodResult OnDisplayEntry(struct MUIP_List_Display *msg) override;

        operator MUI::Listview &()
        {
            return mComponent;
        }

      protected:
        MUI::Listview &muiRoot() const
        {
            return (MUI::Listview &)mComponent;
        }
    };
}