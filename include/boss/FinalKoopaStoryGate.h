#pragma once

class FinalKoopaDemo;

/// Finale Peach's Castle story / skip helper (dispatches on @p phase).
/// Phase @c 1 is used from @c FinalKoopaDemo battle-start script; returns @c false only for unsupported phases (phase < 1).
/// Address: 0x0290FFA8
bool checkFinalKoopaDemoStoryGate_(FinalKoopaDemo* demo, u32 phase);