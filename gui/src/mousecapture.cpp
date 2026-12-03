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

void *ChiakiFindParentConsoleWindow()
{
	// chiaki n'a pas de console à lui : on s'attache un instant à celle du programme
	// qui l'a lancé (le .bat ou cmd), juste pour récupérer sa fenêtre.
	if(!AttachConsole(ATTACH_PARENT_PROCESS))
		return nullptr;
	HWND console = GetConsoleWindow();
	FreeConsole();
	if(!console)
		return nullptr;
	// Avec Windows Terminal, la vraie fenêtre visible est la "propriétaire" de la console
	HWND owner = GetWindow(console, GW_OWNER);
	return owner ? owner : console;
}

void ChiakiShowNativeWindow(void *window, bool show)
{
	if(window && IsWindow(static_cast<HWND>(window)))
		ShowWindow(static_cast<HWND>(window), show ? SW_SHOW : SW_HIDE);
}
#else
void ChiakiConfineCursor(QWindow *) {}
void ChiakiReleaseCursor() {}
bool ChiakiRegisterHideHotkey(QWindow *) { return false; }
bool ChiakiIsHideHotkeyMessage(void *) { return false; }
void *ChiakiFindParentConsoleWindow() { return nullptr; }
void ChiakiShowNativeWindow(void *, bool) {}
#endif
