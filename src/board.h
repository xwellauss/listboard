#pragma once

#include "list.h"

typedef struct
{
	const char* name;
	List* lists;

	UITextInputState list_name_input;

	bool add_button_clicked;
} Board;

void board_init(Board* board);
void board_update(Board* board);
void board_render(Board* board);
void board_destroy(Board* board);
