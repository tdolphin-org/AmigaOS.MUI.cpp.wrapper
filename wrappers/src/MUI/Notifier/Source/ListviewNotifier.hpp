//
//  AmigaOS MUI C++ wrapper
//
//  (c) 2022-2026 TDolphin
//

#pragma once

#include "GroupNotifier.hpp"
#include "MUI/Listview.hpp"

namespace MUI
{
    template <typename T = Listview, typename U = DestGroupNotifier> class ListviewNotifier : public GroupNotifier<T, U>
    {
      public:
        ListviewNotifier() = delete;
        ListviewNotifier(const T &listview)
          : GroupNotifier<T, U>(listview)
        {
        }

        /// @brief [ @b MUIM_Notify, @b MUIA_Listview_DoubleClick ]
        SourceNotifier<T, U> onDoubleClick(const bool doubleClick);
    };

    template <typename T, typename U> SourceNotifier<T, U> inline ListviewNotifier<T, U>::onDoubleClick(const bool doubleClick)
    {
        return SourceNotifier<T, U>(NotifyNotifier<T, U>::mObject, MUIA_Listview_DoubleClick, doubleClick);
    }
}
