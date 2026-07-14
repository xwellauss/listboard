#pragma once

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

	bool add_button_clicked;
} List;

void list_init_style();
void list_update(List* list);
void list_render(List* list);
void list_destroy(List* list);
