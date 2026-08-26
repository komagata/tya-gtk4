#ifndef TYA_GTK4_BINDING_H
#define TYA_GTK4_BINDING_H

#include "tya_runtime.h"
#include <glib-object.h>

GObject *tya_gtk4_object_from_handle(int handle);

TyaValue tya_gtk4_app_new(TyaValue __this, TyaValue app_id, TyaValue options, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_app_run(TyaValue __this, TyaValue app, TyaValue activate, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_app_quit(TyaValue __this, TyaValue app, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_window_new(TyaValue __this, TyaValue app, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_window_present(TyaValue __this, TyaValue window, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_window_close(TyaValue __this, TyaValue window, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_window_set_title(TyaValue __this, TyaValue window, TyaValue title, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_window_set_default_size(TyaValue __this, TyaValue window, TyaValue width, TyaValue height, TyaValue a3);
TyaValue tya_gtk4_window_set_decorated(TyaValue __this, TyaValue window, TyaValue decorated, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_window_set_child(TyaValue __this, TyaValue window, TyaValue child, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_new(TyaValue __this, TyaValue kind, TyaValue text, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_set_text(TyaValue __this, TyaValue widget, TyaValue text, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_get_text(TyaValue __this, TyaValue widget, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_append(TyaValue __this, TyaValue parent, TyaValue child, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_set_bool(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue value, TyaValue a3);
TyaValue tya_gtk4_widget_get_bool(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_set_number(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue value, TyaValue a3);
TyaValue tya_gtk4_widget_get_number(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_add_css_class(TyaValue __this, TyaValue widget, TyaValue name, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_widget_signal(TyaValue __this, TyaValue widget, TyaValue signal, TyaValue fn, TyaValue a3);
TyaValue tya_gtk4_css_load(TyaValue __this, TyaValue text, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_clipboard_set(TyaValue __this, TyaValue text, TyaValue a1, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_timer_quit(TyaValue __this, TyaValue app, TyaValue ms, TyaValue a2, TyaValue a3);
TyaValue tya_gtk4_timer_every(TyaValue __this, TyaValue ms, TyaValue fn, TyaValue a2, TyaValue a3);

#endif
