//-----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "PCSTreeReverseIterator.h"

namespace Azul
{
	PCSTreeReverseIterator::PCSTreeReverseIterator(PCSNode *rootNode) : root(rootNode), current(rootNode), isFirstCycle(true)
	{
		if (root != nullptr) {
			if (root->GetReverse() != nullptr) { 
				current = root->GetReverse();
			}
		}
	}

	PCSNode *PCSTreeReverseIterator::First()
	{
		return current;
	}

	PCSNode *PCSTreeReverseIterator::Next()
	{
		if (current == nullptr) {
			return nullptr;
		}
		assert(current != nullptr);

		current = current->GetReverse();

		if (isFirstCycle && (current == root || current == nullptr)) {
			isFirstCycle = false;
		}

		return current;
	}

	bool PCSTreeReverseIterator::IsDone()
	{
		if (root == nullptr) { return true; }
		return !isFirstCycle && (current == nullptr || current == root->GetReverse());// Went past root
	}

	PCSNode *PCSTreeReverseIterator::Current()
	{
		return current;
	}

}

// ---  End of File ---
