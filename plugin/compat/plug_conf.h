// Fallback copy of the small config-table type used by wf-panel-pi widgets.
#ifndef PLUG_CONF_H
#define PLUG_CONF_H
typedef enum { CONF_TYPE_NONE, CONF_TYPE_BOOL, CONF_TYPE_INT, CONF_TYPE_STRING,
               CONF_TYPE_COLOUR, CONF_TYPE_FONT, CONF_TYPE_LABEL } CONF_TYPE;
typedef struct {
    CONF_TYPE type;
    const char *name;
    const char *label;
    void **value;
    const char *def_val;
} conf_table_t;
#endif
