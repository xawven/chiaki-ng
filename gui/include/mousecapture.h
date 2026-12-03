#ifndef CHIAKI_MOUSECAPTURE_H
#define CHIAKI_MOUSECAPTURE_H

#include <QWindow>

// Bloque le curseur dans la fenêtre pendant la visée à la souris (Windows),
// pour qu'il ne puisse pas sortir sur l'autre écran pendant un mouvement rapide.
void ChiakiConfineCursor(QWindow *window);
void ChiakiReleaseCursor();

// Raccourci global Ctrl+Espace (même quand chiaki est caché) pour cacher / réafficher chiaki.
bool ChiakiRegisterHideHotkey(QWindow *window);
bool ChiakiIsHideHotkeyMessage(void *message);

#endif // CHIAKI_MOUSECAPTURE_H
