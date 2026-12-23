#include <iostream>
#include "ModeState.h"

int main() {
std::cout << "=== STRATEGY PATTERN (MODES) ===\n";

NormalMode normalMode;
EveningMode eveningMode;
PartyMode partyMode;
CinemaMode cinemaMode;

ModeContext modeCtx(&normalMode);

modeCtx.setMode(&normalMode);
modeCtx.setMode(&eveningMode);
modeCtx.setMode(&partyMode);
modeCtx.setMode(&cinemaMode);
modeCtx.setMode(&normalMode);

std::cout << "\n=== STATE & MEMENTO PATTERN (P / N) ===\n";

SystemStateManager stateMgr;

stateMgr.changeState("High Performance");
stateMgr.changeState("Low Power");
stateMgr.changeState("Sleep");

std::cout << "\n--- Pressing P 3 times (Undo) ---\n";

stateMgr.undo();
stateMgr.undo();
stateMgr.undo();

std::cout << "\n--- Pressing N 1 time (Redo) ---\n";

stateMgr.redo();

return 0;
}