#include "main_scene.h"

#include <starlight/core/window/input.h>
#include <starlight/core/ui/ui.h>
#include <starlight/core/ui/style.h>
#include <starlight/audio/audio.h>
#include <starlight/utils/logger.h>

#include <stdbool.h>

static bool button_clicked = false;

static void init()
{
}

static void activate()
{
}

static void update()
{
	if(button_clicked)
	{
		log_debug("Bro clicked the button!\n");
	}
}

static void build_ui()
{
	ui_widget_button("Click me!", &button_clicked);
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
}

Scene main_scene = {"MainScene", init, destroy, activate, deactivate, update, render, build_ui, process_input};
