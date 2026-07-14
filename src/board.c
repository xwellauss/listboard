#include "board.h"
#include "list.h"

#include <starlight/core/ui/style.h>
#include <starlight/core/ui/ui.h>
#include <starlight/utils/math_utils.h>

#include <stb_ds.h>
#include <stdint.h>


static UIStyle board_style;
static UIStyle add_list_button_style;


static void board_add_list(Board* board, const char* name)
{
	List list = (List){.index=(uint16_t)arrlen(board->lists), .name=name, .items=NULL};
	arrpush(board->lists, list);
}

void board_init(Board* board)
{
	list_init_style();

	board_style = ui_style_container_get_default();
	board_style.base.layout.direction = UI_LAYOUT_LEFT_TO_RIGHT;
	board_style.base.layout.sizing.x  = ui_style_size_grow(0, 0);
	board_style.base.layout.sizing.y = ui_style_size_grow(0, 0);

	add_list_button_style = ui_style_button_get_default();
	add_list_button_style.base.layout.sizing.x = ui_style_size_fixed(140);
	add_list_button_style.base.layout.sizing.y = ui_style_size_fixed(36);

	board->lists = NULL;
}

void board_update(Board* board)
{
	for(size_t i = 0; i < arrlen(board->lists); i++)
	{
		list_update(&board->lists[i]);
	}

	if(board->add_button_clicked)
	{
		board_add_list(board, "List 1");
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

	ui_style_push(&add_list_button_style);
	ui_widget_button("Add List", &board->add_button_clicked);
	ui_style_pop();

	ui_container_end();
	ui_style_pop();
}

void board_destroy(Board* board)
{
	for(size_t i = 0; i < arrlen(board->lists); i++)
	{
		list_destroy(&board->lists[i]);
	}

	arrfree(board->lists);
}
