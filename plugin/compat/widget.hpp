// Fallback declaration of the wf-panel-pi widget interface, used only when the
// wf-panel-pi-dev package is not available. The layout must match the panel's
// own PanelWidget class: one std::string member, then these virtual methods in this order.
#ifndef WIDGET_HPP
#define WIDGET_HPP
#include <string>
#include <gtkmm/hvbox.h>
extern "C" {
#include "plug_conf.h"
}
class PanelWidget
{
  public:
    std::string widget_name;
    virtual void widget_init (Gtk::HBox *) {}
    virtual ~PanelWidget () {}
    virtual void widget_command (const char *) {}
    virtual void widget_config_reload () {}
    virtual void widget_set_icon () {}
};
#endif
