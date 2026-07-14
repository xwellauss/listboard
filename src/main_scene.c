#include "main_scene.h"

#include <minwindef.h>
#include <starlight/core/window/input.h>
#include <starlight/core/ui/ui.h>
#include <starlight/core/ui/style.h>
#include <starlight/audio/audio.h>
#include <starlight/utils/math_utils.h>
#include <starlight/utils/logger.h>

#include "board.h"

Board board1;

static void init()
{
	board1.name = "Board 1";
	board_init(&board1);
}

static void activate()
{
}

static void update()
{
	board_update(&board1);
}

static void build_ui()
{
	board_render(&board1);
}

static void render()
{
}

static void process_input()
{
}

static void deactivate()
{
}

static void destroy()
{
	board_destroy(&board1);
}

Scene main_scene = {.scene_name="MainScene", .init=init, .destroy=destroy, .activate=activate, .deactivate=deactivate, .update=update, .render=render, .build_ui=build_ui, .process_input=process_input};
