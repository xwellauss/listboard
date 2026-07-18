#include "list.h"

#include <starlight/core/ui/style.h>
#include <starlight/core/ui/ui.h>
#include <starlight/utils/math_utils.h>

#include <stb_ds.h>

static UIStyle list_style;
static UIStyle list_item_style;
static UIStyle add_item_button_style;
static UIStyle item_name_input_style;


static void list_add_item(List* list)
{
	char* label = malloc(list->item_name_input.length + 1);
	memcpy(label, list->item_name_input.buffer, list->item_name_input.length);
	label[list->item_name_input.length] = '\0';

	ListItem item = (ListItem){ .label = label };
    arrpush(list->items, item);

	ui_text_input_state_reset(&list->item_name_input);
}

void list_init_style()
{
	list_style = ui_style_container_get_default();
	list_style.base.bg_color = hex_to_rgba("#222222", 1.0f);
	list_style.base.layout.direction = UI_LAYOUT_TOP_TO_BOTTOM;
	list_style.base.layout.child_alignment_x = UI_LAYOUT_ALIGN_X_CENTER;
	list_style.base.layout.sizing.x = ui_style_size_fixed(250);
	list_style.base.layout.sizing.y = ui_style_size_fit(0, 0);

	list_item_style = ui_style_text_get_default();
	list_item_style.base.bg_color = hex_to_rgba("#444444", 1.0f);
	list_item_style.base.fg_color = hex_to_rgba("#ffffff", 1.0f);
	list_item_style.base.layout.child_alignment_x = UI_LAYOUT_ALIGN_X_CENTER;
	list_item_style.base.layout.sizing.x = ui_style_size_grow(0, 0);
	list_item_style.base.layout.sizing.y = ui_style_size_fit(0, 32);

	add_item_button_style = ui_style_button_get_default();
	add_item_button_style.base.layout.sizing.x = ui_style_size_grow(0, 0);
	add_item_button_style.base.layout.sizing.y = ui_style_size_fixed(36);

	item_name_input_style = ui_style_text_input_get_default();
}

void list_init(List* list)
{
	ui_text_input_state_init(&list->item_name_input);
}

void list_update(List* list)
{
	if(list->add_button_clicked && list->item_name_input.length != 0)
	{
		list_add_item(list);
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

	ui_style_push(&item_name_input_style);
	ui_widget_text_input("Item Name", &list->item_name_input);
	ui_style_pop();

	ui_container_end();
	ui_style_pop();
}

void list_destroy(List* list)
{
	for(size_t i = 0; i < arrlen(list->items); i++)
	{
		free((void*)list->items[i].label);
	}

	ui_text_input_state_destroy(&list->item_name_input);

	arrfree(list->items);
}
