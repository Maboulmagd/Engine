//--------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//--------------------------------------------------------------

#include "Game.h"

using namespace Azul;

// HACK
Game *poGame = nullptr;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE prevInstance, LPWSTR cmdLine, int cmdShow)
{
	int ValueReturn;

	poGame = new Game("MS2", 4*400, 4*300);
	ValueReturn = poGame->wWinMain(hInstance, prevInstance, cmdLine, cmdShow);

	delete poGame;

	return ValueReturn;
}

// --- End of File ---
