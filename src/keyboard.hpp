#pragma once

// Waits for a key and returns it, like getch. It also notices when the window has
// changed size, so that LINES and COLS are right for the next drawing.
int readKey();
