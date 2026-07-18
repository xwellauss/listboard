#include "board.h"

#include <starlight/core/ui/style.h>
#include <starlight/core/ui/ui.h>
#include <starlight/utils/math_utils.h>

#include <stb_ds.h>
#include <stdint.h>


static UIStyle board_style;
static UIStyle add_list_button_style;
static UIStyle list_name_input_style;
static UIStyle input_container;


static void board_add_list(Board* board)
{
	char* name = malloc(board->list_name_input.length + 1);
	memcpy(name, board->list_name_input.buffer, board->list_name_input.length);
	name[board->list_name_input.length] = '\0';

	List list = (List){.index=(uint16_t)arrlen(board->lists), .name=name, .items=NULL};
	list_init(&list);

	arrpush(board->lists, list);

	ui_text_input_state_reset(&board->list_name_input);
}

void board_init(Board* board)
{
	list_init_style();
	ui_text_input_state_init(&board->list_name_input);

	board_style = ui_style_container_get_default();
	board_style.base.layout.direction = UI_LAYOUT_LEFT_TO_RIGHT;
	board_style.base.layout.sizing.x  = ui_style_size_grow(0, 0);
	board_style.base.layout.sizing.y = ui_style_size_grow(0, 0);

	add_list_button_style = ui_style_button_get_default();
	add_list_button_style.base.layout.sizing.x = ui_style_size_fixed(140);
	add_list_button_style.base.layout.sizing.y = ui_style_size_fixed(36);

	list_name_input_style = ui_style_text_input_get_default();

	input_container = ui_style_container_get_default();
	input_container.base.layout.direction = UI_LAYOUT_TOP_TO_BOTTOM;

	board->lists = NULL;
}

void board_update(Board* board)
{
	for(size_t i = 0; i < arrlen(board->lists); i++)
	{
		list_update(&board->lists[i]);
	}

	if(board->add_button_clicked && board->list_name_input.length != 0)
	{
		board_add_list(board);
	}
}

void board_render(Board* board)
{
	ui_style_push(&board_style);
	ui_container_begin(board->name, NULL);

	for(size_t i = 0; i < arrlen(board->lists); i++)
	{
		list_render(&board->lists[i]);
	}

	ui_style_push(&input_container);
	ui_container_begin("List Input Container", NULL);
	
	ui_style_push(&add_list_button_style);
	ui_widget_button("Add List", &board->add_button_clicked);
	ui_style_pop();

	ui_style_push(&list_name_input_style);
	ui_widget_text_input("List Name", &board->list_name_input);
	ui_style_pop();

	ui_container_end();
	ui_style_pop();


	ui_container_end();
	ui_style_pop();
}

void board_destroy(Board* board)
{
	for(size_t i = 0; i < arrlen(board->lists); i++)
	{
		free((void*)board->lists[i].name);
		list_destroy(&board->lists[i]);
	}

	ui_text_input_state_destroy(&board->list_name_input);
	arrfree(board->lists);
}
