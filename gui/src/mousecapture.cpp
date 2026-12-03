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

static const int chiaki_hide_hotkey_id = 0xC1A1;

bool ChiakiRegisterHideHotkey(QWindow *window)
{
	if(!window)
		return false;
	HWND hwnd = reinterpret_cast<HWND>(window->winId());
	return RegisterHotKey(hwnd, chiaki_hide_hotkey_id, MOD_CONTROL | MOD_NOREPEAT, VK_SPACE);
}

bool ChiakiIsHideHotkeyMessage(void *message)
{
	const MSG *msg = static_cast<const MSG *>(message);
	return msg && msg->message == WM_HOTKEY && msg->wParam == chiaki_hide_hotkey_id;
}
#else
void ChiakiConfineCursor(QWindow *) {}
void ChiakiReleaseCursor() {}
bool ChiakiRegisterHideHotkey(QWindow *) { return false; }
bool ChiakiIsHideHotkeyMessage(void *) { return false; }
#endif
