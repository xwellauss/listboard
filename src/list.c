#include "list.h"

#include <starlight/core/ui/style.h>
#include <starlight/core/ui/ui.h>
#include <starlight/utils/math_utils.h>

#include <stb_ds.h>

static UIStyle list_style;
static UIStyle list_item_style;
static UIStyle add_item_button_style;

static void list_add_item(List* list, const char* label)
{
	ListItem item = (ListItem){ .label = label };
    arrpush(list->items, item);
}

void list_init_style()
{
	list_style = ui_style_container_get_default();
	list_style.base.bg_color = hex_to_rgba("#222222", 1.0f);
	list_style.base.layout.direction = UI_LAYOUT_TOP_TO_BOTTOM;
	list_style.base.layout.child_alignment_x = UI_LAYOUT_ALIGN_X_CENTER;
	list_style.base.layout.sizing.x = ui_style_size_fixed(280);
	list_style.base.layout.sizing.y = ui_style_size_grow(0, 0);

	list_item_style = ui_style_text_get_default();
	list_item_style.base.bg_color = hex_to_rgba("#444444", 1.0f);
	list_item_style.base.fg_color = hex_to_rgba("#ffffff", 1.0f);
	list_item_style.base.layout.sizing.x = ui_style_size_grow(0, 0);
	list_item_style.base.layout.sizing.y = ui_style_size_fit(0, 32);

	add_item_button_style = ui_style_button_get_default();
	add_item_button_style.base.layout.sizing.x = ui_style_size_grow(0, 0);
	add_item_button_style.base.layout.sizing.y = ui_style_size_fixed(36);
}

void list_update(List* list)
{
	if(list->add_button_clicked)
	{
		list_add_item(list, "Item");
	}
}

void list_render(List* list)
{
	ui_style_push(&list_style);
	ui_container_begin(list->name, NULL);
	ui_widget_text(list->name);
	ui_style_push(&list_item_style);

	for(size_t i = 0; i < arrlen(list->items); i++)
	{
		ui_widget_text(list->items[i].label);
	}

	ui_style_pop();

	ui_style_push(&add_item_button_style);
		ui_widget_button("Add Item", &list->add_button_clicked);
	ui_style_pop();

	ui_container_end();
	ui_style_pop();
}

void list_destroy(List* list)
{
	arrfree(list->items);
}
