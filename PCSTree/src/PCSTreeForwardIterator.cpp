//-----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "PCSTreeForwardIterator.h"

namespace Azul
{
	PCSTreeForwardIterator::PCSTreeForwardIterator(PCSNode *rootNode) : root(rootNode), current(rootNode)
	{
	}

	PCSNode *PCSTreeForwardIterator::First()
	{
		return root;
	}

	PCSNode *PCSTreeForwardIterator::Next()
	{
		if (current == nullptr) {
			return nullptr;
		}
		assert(current != nullptr);

		current = current->GetForward();
		return current;
	}

	bool PCSTreeForwardIterator::IsDone()
	{
		return current == nullptr;
	}

	PCSNode *PCSTreeForwardIterator::Current()
	{
		return current;
	}

}

// ---  End of File ---
