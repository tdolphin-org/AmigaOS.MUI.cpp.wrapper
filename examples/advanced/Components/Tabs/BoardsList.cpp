//
//  AmigaOS MUI C++ wrapper
//
//  Advanced Example
//
//  (c) 2022-2026 TDolphin
//

#include "BoardsList.hpp"

#include "Components/DataTypes/BoardRef.hpp"
#include "MUI/Notifier/Notifier.hpp"

#include <proto/exec.h>

namespace Components
{
    BoardsList::BoardsList()
      : mList(MCC::ActionListBuilder().tagFormat("BAR,")
                  .tagTitle("names")
                  .tagFrame(MUI::Frame::Group)
#ifdef MUIA_List_MaxColumns
                  .tagMaxColumns(2)
#endif
                  .object(*this))
      , mComponent(MUI::ListviewBuilder().tagDoubleClick(true).tagList(mList).object())
    {
#ifndef MUIA_List_DoubleClick
        MUI::Notifier::from(mComponent)
            .onDoubleClick(true)
            .notifyObject(mList)
            .method(MUIM_ActionOnDoubleClickEntry);
#endif

        auto item1 = BoardRef { MUIX_B "[0x0a0a] " MUIX_N "Sega", MUIX_B "[0x0a0a] " MUIX_N "Saturn" };
        auto item2 = BoardRef { MUIX_B "[0x0a0a] " MUIX_N "Sony", MUIX_B "[0x0a0a] " MUIX_N "PlayStation" };
        auto item3 = BoardRef { MUIX_B "[0x0a0a] " MUIX_N "Nintendo", MUIX_B "[0x0a0a] " MUIX_N "Switch" };
        auto item4 = BoardRef { MUIX_B "[0x0a0a] " MUIX_N "Microsoft", MUIX_B "[0x0a0a] " MUIX_N "Xbox" };
        auto item5 = BoardRef { MUIX_B "[0x0a0a] " MUIX_N "Google", MUIX_B "[0x0a0a] " MUIX_N "Stadia" };

        mList.InsertSingleBottom(&item1);
        mList.InsertSingleBottom(&item2);
        mList.InsertSingleBottom(&item3);
        mList.InsertSingleBottom(&item4);
        mList.InsertSingleBottom(&item5);
    }

    unsigned long BoardsList::OnActiveEntry()
    {
        return 0;
    }

    unsigned long BoardsList::OnDoubleClickEntry()
    {
        return 0;
    }

    MCC::DispatchMethodResult BoardsList::OnConstructEntry(struct MUIP_List_Construct *msg)
    {
        auto *copy = static_cast<BoardRef *>(AllocPooled(msg->pool, sizeof(BoardRef)));
        if (copy)
            *copy = *reinterpret_cast<BoardRef *>(msg->entry);

        return { reinterpret_cast<unsigned long>(copy), true };
    }

    MCC::DispatchMethodResult BoardsList::OnDestructEntry(struct MUIP_List_Destruct *msg)
    {
        if (msg->entry)
            FreePooled(msg->pool, reinterpret_cast<APTR>(msg->entry), sizeof(BoardRef));

        return { 0, true };
    }

    MCC::DispatchMethodResult BoardsList::OnDisplayEntry(struct MUIP_List_Display *msg)
    {
        static BoardRef displayBoardRef;
        static char vendorHeader[] = MUIX_C "[ID] Vendor";
        static char deviceHeader[] = MUIX_C "[ID] Device";

        auto array = msg->array;
        if (msg->entry)
        {
            displayBoardRef = *reinterpret_cast<BoardRef *>(msg->entry);
            *array++ = displayBoardRef.vendor;
            *array = displayBoardRef.device;
        }
        else
        {
            *array++ = vendorHeader;
            *array = deviceHeader;
        }

        return { 0, true };
    }
}
