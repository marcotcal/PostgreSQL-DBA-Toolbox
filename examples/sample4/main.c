#include <gtk/gtk.h>
#include "db.h"

// --- GObject definition with properties (do the XML automatic binding) ---
#define INTERVENER_TYPE_ITEM (intervener_item_get_type())
G_DECLARE_FINAL_TYPE(IntervenerItem, intervener_item, INTERVENER, ITEM, GObject)

struct _IntervenerItem {
    GObject parent_instance;
    int id;
    char *name;
};

enum { PROP_0, PROP_ID, PROP_NAME, N_PROPS };
static GParamSpec *obj_properties[N_PROPS] = { NULL, };

G_DEFINE_TYPE(IntervenerItem, intervener_item, G_TYPE_OBJECT)

static void intervener_item_get_property(GObject *obj, guint prop_id, GValue *val, GParamSpec *pspec) {
    IntervenerItem *self = INTERVENER_ITEM(obj);
    if (prop_id == PROP_ID) g_value_set_int(val, self->id);
    else if (prop_id == PROP_NAME) g_value_set_string(val, self->name);
}

static void intervener_item_finalize(GObject *obj) {
    g_free(INTERVENER_ITEM(obj)->name);
    G_OBJECT_CLASS(intervener_item_parent_class)->finalize(obj);
}

static void intervener_item_class_init(IntervenerItemClass *klass) {
    GObjectClass *oclass = G_OBJECT_CLASS(klass);
    oclass->get_property = intervener_item_get_property;
    oclass->finalize = intervener_item_finalize;

    obj_properties[PROP_ID] = g_param_spec_int("id", "ID", "ID", 0, G_MAXINT, 0, G_PARAM_READABLE);
    obj_properties[PROP_NAME] = g_param_spec_string("name", "Name", "Name", NULL, G_PARAM_READABLE);
    g_object_class_install_properties(oclass, N_PROPS, obj_properties);
}

static void intervener_item_init(IntervenerItem *self) {}

static IntervenerItem *intervener_item_new(int id, const char *name) {
    IntervenerItem *item = g_object_new(INTERVENER_TYPE_ITEM, NULL);
    item->id = id;
    item->name = g_strdup(name);
    return item;
}

// --- Compact main function ---
static void activate(GtkApplication *app, gpointer user_data) {
    // 1. Ensures that the type is registered before GtkBuilder reads the XML
    g_type_ensure(INTERVENER_TYPE_ITEM);

    // 2. Load the interface created in Cambalache
    GtkBuilder *builder = gtk_builder_new_from_file("window.ui");
    GtkWidget *window = GTK_WIDGET(gtk_builder_get_object(builder, "main_window"));
    GtkColumnView *column_view = GTK_COLUMN_VIEW(gtk_builder_get_object(builder, "column_view"));

    // 3. Fill in the template via ECPG
    GListStore *store = g_list_store_new(INTERVENER_TYPE_ITEM);
    IntervenerRecord *registos = NULL;
    int total = load_interveners(&registos);

    for (int i = 0; i < total; i++) {
        IntervenerItem *item = intervener_item_new(registos[i].id, registos[i].intervener_name);
        g_list_store_append(store, item);
        g_object_unref(item);
    }
    free(registos);

    // 4. Connect the data to the table and display the window.
    GtkSingleSelection *selection = gtk_single_selection_new(G_LIST_MODEL(store));
    gtk_column_view_set_model(column_view, GTK_SELECTION_MODEL(selection));

    gtk_window_set_application(GTK_WINDOW(window), app);
    gtk_window_present(GTK_WINDOW(window));
    g_object_unref(builder);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("pt.exemplo.ecpg.gtk4", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}

