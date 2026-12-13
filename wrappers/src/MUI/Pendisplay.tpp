//
//  AmigaOS MUI C++ wrapper
//
//  (c) 2022-2026 TDolphin
//

#ifndef MUI_PENDISPLAY_TPP_INCLUDE
#error "Pendisplay.tpp should only be included by Pendisplay.hpp"
#endif

namespace MUI
{
    template <typename T, typename U> inline T &PendisplayBuilderTemplate<T, U>::tagReference(const Object *reference)
    {
        this->PushTag(MUIA_Pendisplay_Reference, reference);
        return (T &)*this;
    }

    template <typename T, typename U> inline T &PendisplayBuilderTemplate<T, U>::tagRGBcolor(const RGBColor &rgbColor)
    {
#if defined(AOS_MUI_VERSION_3_8) || defined(AOS_MUI_VERSION_5)
        MUI_RGBcolor rgb { static_cast<ULONG>(rgbColor.red32bit()), static_cast<ULONG>(rgbColor.green32bit()),
                           static_cast<ULONG>(rgbColor.blue32bit()) };
#else
        MUI_RGBColor rgb { static_cast<ULONG>(rgbColor.red32bit()), static_cast<ULONG>(rgbColor.green32bit()),
                           static_cast<ULONG>(rgbColor.blue32bit()) };
#endif
        this->PushTag(MUIA_Pendisplay_RGBcolor, &rgb);
        return (T &)*this;
    }

    template <typename T, typename U> inline T &PendisplayBuilderTemplate<T, U>::tagSpec(const MUI_PenSpec *spec)
    {
        this->PushTag(MUIA_Pendisplay_Spec, spec);
        return (T &)*this;
    }

#ifdef MUIA_Pendisplay_ARGB
    template <typename T, typename U> inline T &PendisplayBuilderTemplate<T, U>::tagARGB(const unsigned long argb)
    {
        this->PushTag(MUIA_Pendisplay_ARGB, argb);
        return (T &)*this;
    }
#endif

#ifdef MUIA_Pendisplay_XRGB
    template <typename T, typename U> inline T &PendisplayBuilderTemplate<T, U>::tagXRGB(const unsigned long xrgb)
    {
        this->PushTag(MUIA_Pendisplay_XRGB, xrgb);
        return (T &)*this;
    }
#endif
}
