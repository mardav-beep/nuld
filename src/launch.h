#pragma once
// starting an entry (phase 11): render thread
#include "launcher.h"

const char *launch_problem(int i, int other); // other: ○ held, the engine the settings do not name
extern const char *launch_err;
extern char self_path[128]; // main
void restart_self(void);
void launch(int i, int other);
