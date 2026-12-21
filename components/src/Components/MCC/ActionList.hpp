//
//  AmigaOS MUI C++ wrapper
//
//  Components
//
//  (c) 2022-2026 TDolphin
//

#pragma once

#include "Core/ActionRoot.hpp"
#include "MUI/List.hpp"

namespace Components::MCC
{
    class ActionListDispatcher : public ActionDispatcherRoot
    {
      public:
        /// @brief called when entry activated in list
        virtual unsigned long OnActiveEntry() = 0;

#ifdef MUIA_List_DoubleClick
        /// @brief called when entry double clicked in list
        virtual unsigned long OnDoubleClickEntry() override = 0;
#endif

#ifdef MUIM_List_Construct
        /// @brief Override list entry construction; an unhandled result delegates to MUI.
        virtual DispatchMethodResult OnConstructEntry(struct MUIP_List_Construct *)
        {
            return {};
        }
#endif

#ifdef MUIM_List_Destruct
        /// @brief Override list entry destruction; an unhandled result delegates to MUI.
        virtual DispatchMethodResult OnDestructEntry(struct MUIP_List_Destruct *)
        {
            return {};
        }
#endif

#ifdef MUIM_List_Display
        /// @brief Override list entry display; an unhandled result delegates to MUI.
        virtual DispatchMethodResult OnDisplayEntry(struct MUIP_List_Display *)
        {
            return {};
        }
#endif
    };

    class ActionListBuilder : public MUI::ListBuilderTemplate<ActionListBuilder, ActionRoot<MUI::List>>
    {
      public:
        ActionListBuilder();

        ActionRoot<MUI::List> object(ActionListDispatcher &dispatcher);
    };
}
