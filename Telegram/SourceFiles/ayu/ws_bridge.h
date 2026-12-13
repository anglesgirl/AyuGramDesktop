// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

namespace AyuWsBridge {

// Starts the in-process CF WebSocket bridge (local MTProto proxy on
// 127.0.0.1:1443) when enabled in AyuSettings and points the current
// proxy setting at it. Safe to call repeatedly; restarts on change.
void ApplyFromSettings();

void Stop();

} // namespace AyuWsBridge
