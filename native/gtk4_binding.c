#include "gtk4_binding.h"

#include <gtk/gtk.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HANDLES 8192

static GObject *handles[MAX_HANDLES];
static bool gtk_ready = false;
static int stack_page_counter = 0;

typedef struct {
  TyaValue fn;
  TyaValue app_obj;
} AppSignal;

typedef struct {
  TyaValue fn;
} WidgetSignal;

typedef struct {
  GtkApplication *app;
} QuitTimer;

typedef struct {
  TyaValue fn;
} EveryTimer;

static void fail(const char *op) {
  int len = snprintf(NULL, 0, "gtk4 %s failed", op);
  char *msg = (char *)malloc((size_t)len + 1);
  snprintf(msg, (size_t)len + 1, "gtk4 %s failed", op);
  tya_raise(tya_string(msg));
}

static void ensure_gtk(const char *op) {
  if (gtk_ready) return;
  if (!gtk_init_check()) fail(op);
  gtk_ready = true;
}

static int next_handle(GObject *object, const char *op) {
  if (object == NULL) fail(op);
  for (int i = 1; i < MAX_HANDLES; i++) {
    if (handles[i] == NULL) {
      handles[i] = object;
      g_object_ref(object);
      return i;
    }
  }
  fail(op);
  return 0;
}

static int handle_id(TyaValue value, const char *op) {
  if (value.kind != TYA_NUMBER) fail(op);
  return (int)value.number;
}

static GObject *object_for(TyaValue value, const char *op) {
  int id = handle_id(value, op);
  if (id <= 0 || id >= MAX_HANDLES || handles[id] == NULL) fail(op);
  return handles[id];
}

GObject *tya_gtk4_object_from_handle(int handle) {
  if (handle <= 0 || handle >= MAX_HANDLES) return NULL;
  return handles[handle];
}

static GtkWidget *widget_for(TyaValue value, const char *op) {
  return GTK_WIDGET(object_for(value, op));
}

static GtkApplication *app_for(TyaValue value, const char *op) {
  return GTK_APPLICATION(object_for(value, op));
}

static const char *str_arg(TyaValue value) {
  if (value.kind == TYA_STRING && value.string != NULL) return value.string;
  return "";
}

static void on_activate(GtkApplication *app, gpointer data) {
  (void)app;
  AppSignal *signal = (AppSignal *)data;
  tya_call1(signal->fn, signal->app_obj);
}

static void on_widget_signal(GtkWidget *widget, gpointer data) {
  (void)widget;
  WidgetSignal *signal = (WidgetSignal *)data;
  tya_call1(signal->fn, tya_nil());
}

static gboolean quit_later(gpointer data) {
  QuitTimer *timer = (QuitTimer *)data;
  g_application_quit(G_APPLICATION(timer->app));
  free(timer);
  return G_SOURCE_REMOVE;
}

static gboolean tick_later(gpointer data) {
  EveryTimer *timer = (EveryTimer *)data;
  TyaValue result = tya_call1(timer->fn, tya_nil());
  if (!tya_truthy(result)) {
    free(timer);
    return G_SOURCE_REMOVE;
  }
  return G_SOURCE_CONTINUE;
}

TyaValue tya_gtk4_app_new(TyaValue __this, TyaValue app_id, TyaValue options, TyaValue a2, TyaValue a3) {
  (void)__this; (void)options; (void)a2; (void)a3;
  ensure_gtk("initialize");
  GtkApplication *app = gtk_application_new(str_arg(app_id), G_APPLICATION_DEFAULT_FLAGS);
  return tya_number(next_handle(G_OBJECT(app), "application new"));
}

TyaValue tya_gtk4_app_run(TyaValue __this, TyaValue app, TyaValue activate, TyaValue app_obj, TyaValue a3) {
  (void)__this; (void)a3;
  GtkApplication *gtk_app = app_for(app, "application run");
  AppSignal *signal = (AppSignal *)malloc(sizeof(AppSignal));
  signal->fn = activate;
  signal->app_obj = app_obj;
  g_signal_connect(gtk_app, "activate", G_CALLBACK(on_activate), signal);
  int argc = 0;
  char **argv = NULL;
  int status = g_application_run(G_APPLICATION(gtk_app), argc, argv);
  return tya_number(status);
}

TyaValue tya_gtk4_app_quit(TyaValue __this, TyaValue app, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  g_application_quit(G_APPLICATION(app_for(app, "application quit")));
  return tya_nil();
}

TyaValue tya_gtk4_timer_quit(TyaValue __this, TyaValue app, TyaValue ms, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  QuitTimer *timer = (QuitTimer *)malloc(sizeof(QuitTimer));
  timer->app = app_for(app, "application timer quit");
  g_timeout_add((guint)ms.number, quit_later, timer);
  return tya_nil();
}

TyaValue tya_gtk4_timer_every(TyaValue __this, TyaValue ms, TyaValue fn, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  EveryTimer *timer = (EveryTimer *)malloc(sizeof(EveryTimer));
  timer->fn = fn;
  g_timeout_add((guint)ms.number, tick_later, timer);
  return tya_nil();
}

TyaValue tya_gtk4_window_new(TyaValue __this, TyaValue app, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  GtkWidget *window = gtk_application_window_new(app_for(app, "window new"));
  return tya_number(next_handle(G_OBJECT(window), "window new"));
}

TyaValue tya_gtk4_window_present(TyaValue __this, TyaValue window, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  gtk_window_present(GTK_WINDOW(widget_for(window, "window present")));
  return tya_nil();
}

TyaValue tya_gtk4_window_close(TyaValue __this, TyaValue window, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  gtk_window_close(GTK_WINDOW(widget_for(window, "window close")));
  return tya_nil();
}

TyaValue tya_gtk4_window_set_title(TyaValue __this, TyaValue window, TyaValue title, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  gtk_window_set_title(GTK_WINDOW(widget_for(window, "window title")), str_arg(title));
  return tya_nil();
}

TyaValue tya_gtk4_window_set_default_size(TyaValue __this, TyaValue window, TyaValue width, TyaValue height, TyaValue a3) {
  (void)__this; (void)a3;
  gtk_window_set_default_size(GTK_WINDOW(widget_for(window, "window size")), (int)width.number, (int)height.number);
  return tya_nil();
}

TyaValue tya_gtk4_window_set_decorated(TyaValue __this, TyaValue window, TyaValue decorated, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  gtk_window_set_decorated(GTK_WINDOW(widget_for(window, "window decorated")), decorated.boolean);
  return tya_nil();
}

TyaValue tya_gtk4_window_set_child(TyaValue __this, TyaValue window, TyaValue child, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  gtk_window_set_child(GTK_WINDOW(widget_for(window, "window child")), widget_for(child, "window child"));
  return tya_nil();
}

TyaValue tya_gtk4_widget_new(TyaValue __this, TyaValue kind, TyaValue text, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  ensure_gtk("initialize");
  const char *k = str_arg(kind);
  GtkWidget *w = NULL;
  if (strcmp(k, "box-v") == 0) w = gtk_box_new(GTK_ORIENTATION_VERTICAL, (int)text.number);
  else if (strcmp(k, "box-h") == 0) w = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, (int)text.number);
  else if (strcmp(k, "label") == 0) w = gtk_label_new(str_arg(text));
  else if (strcmp(k, "button") == 0) w = gtk_button_new_with_label(str_arg(text));
  else if (strcmp(k, "entry") == 0) w = gtk_entry_new();
  else if (strcmp(k, "switch") == 0) w = gtk_switch_new();
  else if (strcmp(k, "check") == 0) w = gtk_check_button_new_with_label(str_arg(text));
  else if (strcmp(k, "listbox") == 0) w = gtk_list_box_new();
  else if (strcmp(k, "scrolled") == 0) w = gtk_scrolled_window_new();
  else if (strcmp(k, "stack") == 0) w = gtk_stack_new();
  else if (strcmp(k, "notebook") == 0) w = gtk_notebook_new();
  else if (strcmp(k, "headerbar") == 0) w = gtk_header_bar_new();
  else if (strcmp(k, "progress") == 0) w = gtk_progress_bar_new();
  else if (strcmp(k, "spinner") == 0) w = gtk_spinner_new();
  else if (strcmp(k, "textview") == 0) w = gtk_text_view_new();
  else if (strcmp(k, "image") == 0) w = gtk_image_new_from_file(str_arg(text));
  else if (strcmp(k, "picture") == 0) {
    const char *path = str_arg(text);
    w = path[0] == '\0' ? gtk_picture_new() : gtk_picture_new_for_filename(path);
  }
  else if (strcmp(k, "dropdown") == 0) {
    char **items = g_strsplit(str_arg(text), ",", -1);
    w = gtk_drop_down_new_from_strings((const char * const *)items);
    g_strfreev(items);
  }
  else w = gtk_label_new(str_arg(text));
  return tya_number(next_handle(G_OBJECT(w), "widget new"));
}

TyaValue tya_gtk4_widget_set_text(TyaValue __this, TyaValue widget, TyaValue text, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  GtkWidget *w = widget_for(widget, "set text");
  if (GTK_IS_LABEL(w)) gtk_label_set_text(GTK_LABEL(w), str_arg(text));
  else if (GTK_IS_BUTTON(w)) gtk_button_set_label(GTK_BUTTON(w), str_arg(text));
  else if (GTK_IS_ENTRY(w)) gtk_editable_set_text(GTK_EDITABLE(w), str_arg(text));
  else if (GTK_IS_PROGRESS_BAR(w)) {
    gtk_progress_bar_set_text(GTK_PROGRESS_BAR(w), str_arg(text));
    gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(w), TRUE);
  }
  return tya_nil();
}

TyaValue tya_gtk4_widget_get_text(TyaValue __this, TyaValue widget, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  GtkWidget *w = widget_for(widget, "get text");
  if (GTK_IS_LABEL(w)) return tya_string(strdup(gtk_label_get_text(GTK_LABEL(w))));
  if (GTK_IS_BUTTON(w)) return tya_string(strdup(gtk_button_get_label(GTK_BUTTON(w))));
  if (GTK_IS_ENTRY(w)) return tya_string(strdup(gtk_editable_get_text(GTK_EDITABLE(w))));
  return tya_string("");
}

TyaValue tya_gtk4_widget_append(TyaValue __this, TyaValue parent, TyaValue child, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  GtkWidget *p = widget_for(parent, "append");
  GtkWidget *c = widget_for(child, "append");
  if (GTK_IS_BOX(p)) gtk_box_append(GTK_BOX(p), c);
  else if (GTK_IS_LIST_BOX(p)) gtk_list_box_append(GTK_LIST_BOX(p), c);
  else if (GTK_IS_SCROLLED_WINDOW(p)) gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(p), c);
  else if (GTK_IS_STACK(p)) {
    char name[32];
    snprintf(name, sizeof(name), "page%d", stack_page_counter++);
    gtk_stack_add_named(GTK_STACK(p), c, name);
  }
  return tya_nil();
}

TyaValue tya_gtk4_widget_set_bool(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue value, TyaValue a3) {
  (void)__this; (void)a3;
  GtkWidget *w = widget_for(widget, "set bool");
  const char *p = str_arg(prop);
  if (GTK_IS_SWITCH(w) && strcmp(p, "active") == 0) gtk_switch_set_active(GTK_SWITCH(w), value.boolean);
  else if (GTK_IS_CHECK_BUTTON(w) && strcmp(p, "active") == 0) gtk_check_button_set_active(GTK_CHECK_BUTTON(w), value.boolean);
  else if (GTK_IS_TEXT_VIEW(w) && strcmp(p, "editable") == 0) gtk_text_view_set_editable(GTK_TEXT_VIEW(w), value.boolean);
  else if (GTK_IS_TEXT_VIEW(w) && strcmp(p, "monospace") == 0) gtk_text_view_set_monospace(GTK_TEXT_VIEW(w), value.boolean);
  return tya_nil();
}

TyaValue tya_gtk4_widget_get_bool(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  GtkWidget *w = widget_for(widget, "get bool");
  const char *p = str_arg(prop);
  if (GTK_IS_SWITCH(w) && strcmp(p, "active") == 0) return tya_bool(gtk_switch_get_active(GTK_SWITCH(w)));
  if (GTK_IS_CHECK_BUTTON(w) && strcmp(p, "active") == 0) return tya_bool(gtk_check_button_get_active(GTK_CHECK_BUTTON(w)));
  return tya_bool(false);
}

TyaValue tya_gtk4_widget_set_number(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue value, TyaValue a3) {
  (void)__this; (void)a3;
  GtkWidget *w = widget_for(widget, "set number");
  const char *p = str_arg(prop);
  if (GTK_IS_PROGRESS_BAR(w) && strcmp(p, "fraction") == 0) gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(w), value.number);
  else if (GTK_IS_IMAGE(w) && strcmp(p, "pixel_size") == 0) gtk_image_set_pixel_size(GTK_IMAGE(w), (int)value.number);
  else if (GTK_IS_DROP_DOWN(w) && strcmp(p, "selected") == 0) gtk_drop_down_set_selected(GTK_DROP_DOWN(w), (guint)value.number);
  else if (strcmp(p, "margin-top") == 0) gtk_widget_set_margin_top(w, (int)value.number);
  else if (strcmp(p, "margin-right") == 0) gtk_widget_set_margin_end(w, (int)value.number);
  else if (strcmp(p, "margin-bottom") == 0) gtk_widget_set_margin_bottom(w, (int)value.number);
  else if (strcmp(p, "margin-left") == 0) gtk_widget_set_margin_start(w, (int)value.number);
  return tya_nil();
}

TyaValue tya_gtk4_widget_add_css_class(TyaValue __this, TyaValue widget, TyaValue name, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  gtk_widget_add_css_class(widget_for(widget, "add css class"), str_arg(name));
  return tya_nil();
}

TyaValue tya_gtk4_widget_get_number(TyaValue __this, TyaValue widget, TyaValue prop, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a2; (void)a3;
  GtkWidget *w = widget_for(widget, "get number");
  const char *p = str_arg(prop);
  if (GTK_IS_DROP_DOWN(w) && strcmp(p, "selected") == 0) return tya_number((double)gtk_drop_down_get_selected(GTK_DROP_DOWN(w)));
  return tya_number(0);
}

TyaValue tya_gtk4_widget_signal(TyaValue __this, TyaValue widget, TyaValue signal_name, TyaValue fn, TyaValue a3) {
  (void)__this; (void)a3;
  WidgetSignal *signal = (WidgetSignal *)malloc(sizeof(WidgetSignal));
  signal->fn = fn;
  g_signal_connect(widget_for(widget, "signal"), str_arg(signal_name), G_CALLBACK(on_widget_signal), signal);
  return tya_nil();
}

TyaValue tya_gtk4_css_load(TyaValue __this, TyaValue text, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  ensure_gtk("initialize");
  GtkCssProvider *provider = gtk_css_provider_new();
  gtk_css_provider_load_from_string(provider, str_arg(text));
  GdkDisplay *display = gdk_display_get_default();
  if (display != NULL) {
    gtk_style_context_add_provider_for_display(display, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
  }
  return tya_number(next_handle(G_OBJECT(provider), "css load"));
}

TyaValue tya_gtk4_clipboard_set(TyaValue __this, TyaValue text, TyaValue a1, TyaValue a2, TyaValue a3) {
  (void)__this; (void)a1; (void)a2; (void)a3;
  ensure_gtk("initialize");
  GdkDisplay *display = gdk_display_get_default();
  if (display == NULL) return tya_nil();
  GdkClipboard *clipboard = gdk_display_get_clipboard(display);
  if (clipboard != NULL) gdk_clipboard_set_text(clipboard, str_arg(text));
  return tya_nil();
}
