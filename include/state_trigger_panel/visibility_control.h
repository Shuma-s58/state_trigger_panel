#ifndef STATE_TRIGGER_PANEL__VISIBILITY_CONTROL_H_
#define STATE_TRIGGER_PANEL__VISIBILITY_CONTROL_H_

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define STATE_TRIGGER_PANEL_EXPORT __attribute__ ((dllexport))
    #define STATE_TRIGGER_PANEL_IMPORT __attribute__ ((dllimport))
  #else
    #define STATE_TRIGGER_PANEL_EXPORT __declspec(dllexport)
    #define STATE_TRIGGER_PANEL_IMPORT __declspec(dllimport)
  #endif
  #ifdef STATE_TRIGGER_PANEL_BUILDING_LIBRARY
    #define STATE_TRIGGER_PANEL_PUBLIC STATE_TRIGGER_PANEL_EXPORT
  #else
    #define STATE_TRIGGER_PANEL_PUBLIC STATE_TRIGGER_PANEL_IMPORT
  #endif
  #define STATE_TRIGGER_PANEL_PUBLIC_TYPE STATE_TRIGGER_PANEL_PUBLIC
  #define STATE_TRIGGER_PANEL_LOCAL
#else
  #define STATE_TRIGGER_PANEL_EXPORT __attribute__ ((visibility("default")))
  #define STATE_TRIGGER_PANEL_IMPORT
  #if __GNUC__ >= 4
    #define STATE_TRIGGER_PANEL_PUBLIC __attribute__ ((visibility("default")))
    #define STATE_TRIGGER_PANEL_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define STATE_TRIGGER_PANEL_PUBLIC
    #define STATE_TRIGGER_PANEL_LOCAL
  #endif
  #define STATE_TRIGGER_PANEL_PUBLIC_TYPE
#endif

#endif  // STATE_TRIGGER_PANEL__VISIBILITY_CONTROL_H_
