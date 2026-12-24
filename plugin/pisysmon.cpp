// pisysmon: wf-panel-pi taskbar widget that shows the CPU temperature and the
// 5 V input voltage (Raspberry Pi 5 PMIC). Click it to open the pi-sysmon panel.
// Copyright (c) 2026 claude-cowork-unofficial. Personal use only, see LICENSE
#include <glibmm.h>
#include <gtkmm/button.h>
#include <gtkmm/box.h>
#include <gtkmm/label.h>
#include <gio/gio.h>
#include <widget.hpp>
#include <cstdio>
#include <cstring>
#include <string>
#include <iomanip>

extern "C" {
static conf_table_t conf_table[1] = { {CONF_TYPE_NONE, NULL, NULL, NULL, NULL} };
}

class WidgetPiSysmon : public PanelWidget
{
    std::unique_ptr<Gtk::Button> button;
    std::unique_ptr<Gtk::Label> text;
    sigc::connection timer;
    double temp_c = -1000;
    double volts = -1;
    bool busy = false;
    bool have_vcgencmd = true;

    static void got_volts (GObject *src, GAsyncResult *res, gpointer data)
    {
        WidgetPiSysmon *self = (WidgetPiSysmon *) data;
        char *out = NULL;
        GError *err = NULL;
        if (g_subprocess_communicate_utf8_finish (G_SUBPROCESS (src), res, &out, NULL, &err) && out)
        {
            // line looks like:  EXT5V_V volt(24)=5.12282000V
            const char *p = strstr (out, "EXT5V_V");
            if (p && (p = strchr (p, '='))) self->volts = g_ascii_strtod (p + 1, NULL);
        }
        if (err) g_error_free (err);
        g_free (out);
        g_object_unref (src);
        self->busy = false;
        self->show ();
    }

    void read_temp ()
    {
        FILE *f = fopen ("/sys/class/thermal/thermal_zone0/temp", "r");
        if (!f) return;
        long t;
        if (fscanf (f, "%ld", &t) == 1) temp_c = t / 1000.0;
        fclose (f);
    }

    void read_volts ()
    {
        if (busy || !have_vcgencmd) return;
        GError *err = NULL;
        GSubprocess *sp = g_subprocess_new ((GSubprocessFlags) (G_SUBPROCESS_FLAGS_STDOUT_PIPE | G_SUBPROCESS_FLAGS_STDERR_SILENCE),
                                            &err, "vcgencmd", "pmic_read_adc", "EXT5V_V", NULL);
        if (!sp)
        {
            if (err) g_error_free (err);
            have_vcgencmd = false;
            return;
        }
        busy = true;
        g_subprocess_communicate_utf8_async (sp, NULL, NULL, got_volts, this);
    }

    void show ()
    {
        std::string t = temp_c > -999 ? Glib::ustring::format (std::fixed, std::setprecision (1), temp_c) + "°C" : "--";
        std::string v = volts > 0 ? Glib::ustring::format (std::fixed, std::setprecision (2), volts) + " V" : "-- V";
        const char *tcol = temp_c >= 80 ? "#FF6B6B" : (temp_c >= 70 ? "#FFB347" : NULL);
        const char *vcol = (volts > 0 && volts < 4.65) ? "#FF6B6B" : ((volts > 0 && volts < 4.85) ? "#FFB347" : NULL);
        std::string m;
        m += tcol ? std::string ("<span foreground=\"") + tcol + "\">" + t + "</span>" : t;
        m += "   ";
        m += vcol ? std::string ("<span foreground=\"") + vcol + "\">" + v + "</span>" : v;
        text->set_markup (m);
        std::string tip = "CPU temperature " + t + "\nInput voltage " + v;
        if (volts > 0 && volts < 4.65) tip += "\nVoltage is too low: check the power supply";
        tip += "\nClick for details";
        button->set_tooltip_text (tip);
    }

    bool tick ()
    {
        read_temp ();
        read_volts ();
        show ();
        return true;
    }

  public:
    void widget_init (Gtk::HBox *container) override
    {
        button = std::make_unique<Gtk::Button> ();
        button->set_name ("pisysmon");
        button->set_relief (Gtk::RELIEF_NONE);
        text = std::make_unique<Gtk::Label> ("");
        text->set_margin_start (2);
        text->set_margin_end (2);
        button->add (*text);
        button->signal_clicked ().connect ([] () {
            g_spawn_command_line_async ("pi-sysmon --toggle", NULL);
        });
        container->pack_start (*button, false, false);
        button->show_all ();
        tick ();
        timer = Glib::signal_timeout ().connect_seconds (sigc::mem_fun (*this, &WidgetPiSysmon::tick), 2);
    }

    void widget_set_icon () override { show (); }

    virtual ~WidgetPiSysmon ()
    {
        timer.disconnect ();
        // an in-flight vcgencmd call must not call back into a deleted widget
        while (busy) g_main_context_iteration (NULL, TRUE);
    }
};

extern "C" {
    PanelWidget *create () { return new WidgetPiSysmon; }
    void destroy (PanelWidget *w) { delete w; }
    const conf_table_t *config_params (void) { return conf_table; }
    const char *display_name (void) { return "Temperature and Voltage"; }
    const char *display_desc (void) { return "CPU temperature and 5V input voltage"; }
    const char *package_name (void) { return "wfplug_pisysmon"; }
}
