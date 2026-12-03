#include "mousecapture.h"

#if defined(Q_OS_WIN)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

void ChiakiConfineCursor(QWindow *window)
{
	if(!window)
		return;
	HWND hwnd = reinterpret_cast<HWND>(window->winId());
	RECT rect;
	if(!GetClientRect(hwnd, &rect))
		return;
	POINT top_left = { rect.left, rect.top };
	POINT bottom_right = { rect.right, rect.bottom };
	ClientToScreen(hwnd, &top_left);
	ClientToScreen(hwnd, &bottom_right);
	RECT screen_rect = { top_left.x, top_left.y, bottom_right.x, bottom_right.y };
	ClipCursor(&screen_rect);
}

void ChiakiReleaseCursor()
{
	ClipCursor(nullptr);
}
#else
void ChiakiConfineCursor(QWindow *) {}
void ChiakiReleaseCursor() {}
#endif
