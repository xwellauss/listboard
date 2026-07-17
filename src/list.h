#pragma once

#include <starlight/core/ui/widget.h>

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
	const char* label;
} ListItem;

typedef struct
{
	const char* name;
	uint16_t index;
	ListItem* items;
	UITextInputState item_name_input;

	bool add_button_clicked;
} List;

void list_init_style();

void list_init(List* list);
void list_update(List* list);
void list_render(List* list);
void list_destroy(List* list);
