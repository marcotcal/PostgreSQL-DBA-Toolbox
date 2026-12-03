#include <gtk/gtk.h>
#include "db.h"

// --- Definição do GObject para representar cada linha ---
#define INTERVENER_TYPE_ITEM (intervener_item_get_type())
G_DECLARE_FINAL_TYPE(IntervenerItem, intervener_item, INTERVENER, ITEM, GObject)

struct _IntervenerItem {
    GObject parent_instance;
    int id;
    char *name;
};

G_DEFINE_TYPE(IntervenerItem, intervener_item, G_TYPE_OBJECT)

static void intervener_item_finalize(GObject *object) {
    IntervenerItem *self = INTERVENER_ITEM(object);
    g_free(self->name);
    G_OBJECT_CLASS(intervener_item_parent_class)->finalize(object);
}

static void intervener_item_class_init(IntervenerItemClass *klass) {
    G_OBJECT_CLASS(klass)->finalize = intervener_item_finalize;
}

static void intervener_item_init(IntervenerItem *self) {}

static IntervenerItem *intervener_item_new(int id, const char *name) {
    IntervenerItem *item = g_object_new(INTERVENER_TYPE_ITEM, NULL);
    item->id = id;
    item->name = g_strdup(name);
    return item;
}

// --- Callbacks para construir e preencher as células da tabela ---
static void setup_label_cb(GtkSignalListItemFactory *factory, GtkListItem *list_item) {
    GtkWidget *label = gtk_label_new(NULL);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0); // Alinhar à esquerda
    gtk_list_item_set_child(list_item, label);
}

static void bind_id_cb(GtkSignalListItemFactory *factory, GtkListItem *list_item) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    IntervenerItem *item = gtk_list_item_get_item(list_item);
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", item->id);
    gtk_label_set_text(GTK_LABEL(label), buf);
}

static void bind_name_cb(GtkSignalListItemFactory *factory, GtkListItem *list_item) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    IntervenerItem *item = gtk_list_item_get_item(list_item);
    gtk_label_set_text(GTK_LABEL(label), item->name);
}

// --- Construção da Janela Principal ---
static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Lista de Intervenientes (ECPG + GTK4)");
    gtk_window_set_default_size(GTK_WINDOW(window), 450, 350);

    // 1. Criar o modelo de dados (GListStore) e preenchê-lo via ECPG
    GListStore *store = g_list_store_new(INTERVENER_TYPE_ITEM);
    IntervenerRecord *registos = NULL;
    int total = carregar_interveners(&registos);

    if (total > 0 && registos != NULL) {
        for (int i = 0; i < total; i++) {
            IntervenerItem *item = intervener_item_new(registos[i].id, registos[i].intervener_name);
            g_list_store_append(store, item);
            g_object_unref(item);
        }
        free(registos);
    }

    // 2. Criar o modelo de seleção e a GtkColumnView
    GtkSingleSelection *selection = gtk_single_selection_new(G_LIST_MODEL(store));
    GtkWidget *column_view = gtk_column_view_new(GTK_SELECTION_MODEL(selection));

    // 3. Configurar Coluna 1: ID
    GtkListItemFactory *factory_id = gtk_signal_list_item_factory_new();
    g_signal_connect(factory_id, "setup", G_CALLBACK(setup_label_cb), NULL);
    g_signal_connect(factory_id, "bind", G_CALLBACK(bind_id_cb), NULL);
    GtkColumnViewColumn *col_id = gtk_column_view_column_new("ID", factory_id);
    gtk_column_view_column_set_fixed_width(col_id, 80);
    gtk_column_view_append_column(GTK_COLUMN_VIEW(column_view), col_id);

    // 4. Configurar Coluna 2: Intervener Name
    GtkListItemFactory *factory_name = gtk_signal_list_item_factory_new();
    g_signal_connect(factory_name, "setup", G_CALLBACK(setup_label_cb), NULL);
    g_signal_connect(factory_name, "bind", G_CALLBACK(bind_name_cb), NULL);
    GtkColumnViewColumn *col_name = gtk_column_view_column_new("Nome do Interveniente", factory_name);
    gtk_column_view_column_set_expand(col_name, TRUE);
    gtk_column_view_append_column(GTK_COLUMN_VIEW(column_view), col_name);

    // 5. Colocar numa janela com scroll
    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), column_view);
    gtk_window_set_child(GTK_WINDOW(window), scrolled);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("pt.exemplo.ecpg.gtk4", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}

