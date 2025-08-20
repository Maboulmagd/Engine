//-----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "PCSTree.h"
#include "PCSNode.h"

namespace Azul
{

	// constructor
	PCSTree::PCSTree() : pRoot(nullptr)
	{
		mInfo.currNumLevels = 0;
		mInfo.currNumNodes = 0;
		mInfo.maxNumLevels = 0;
		mInfo.maxNumNodes = 0;
	};

	// destructor
	PCSTree::~PCSTree()
	{
		AZUL_REPLACE_ME(0);
	};


	// get Root
	PCSNode* PCSTree::GetRoot() const
	{
		return pRoot;
	}


	// insert
	void PCSTree::Insert(PCSNode* const pInNode, PCSNode* const pParent)
	{
		assert(pInNode != nullptr);
		assert(pInNode != pParent);// Nodes should be different

		// If tree is empty
		if (pRoot == nullptr) {
			assert(pParent == nullptr);
			pRoot = pInNode;

			mInfo.currNumNodes += 1;
			mInfo.currNumLevels += 1;// New level
			mInfo.maxNumLevels = 1;
			mInfo.maxNumNodes = 1;
		}

		else {
			assert(pRoot != nullptr);
			assert(pParent != nullptr);
			assert(pRoot != pInNode);// Should be inserting different node

			// Need to compare depth of where new node would go with the tree's depth...
			// If both are equal, no new level, else if node's depth > tree's num levels depth, we have a new level
			// and MAY also need to update maxNumLevels (but that is easy with ternary operator, like how I'm doing it at the moment).

			mInfo.currNumNodes += 1;
			const int treeDepth = GetMaxDepth(pRoot);

			if (pParent->GetChild() == nullptr) {
				pInNode->SetPrevSibling(nullptr);
				pInNode->SetNextSibling(nullptr);
				pInNode->SetParent(pParent);

				pInNode->SetReverse(pParent);

				// Need to find forward node to link pInNode forward correctly...
				PCSNode* pParentCopy = pParent;
				while (pParentCopy != nullptr && pParentCopy->GetNextSibling() == nullptr) {
					pParentCopy = pParentCopy->GetParent();
				}

				if (pParentCopy == nullptr) {// Moved above root
					pInNode->SetForward(nullptr);

					// This is now last node in forward iterator...so simply set root's reverse ptr to this node
					pRoot->SetReverse(pInNode);
				}
				else {
					assert(pParentCopy != nullptr);

					pInNode->SetForward(pParentCopy->GetNextSibling());
					if (pParentCopy->GetNextSibling() != nullptr) { pParentCopy->GetNextSibling()->SetReverse(pInNode); }
				}

				pParent->SetForward(pInNode);
				pParent->SetChild(pInNode);
			}

			else {
				assert(pParent->GetChild() != nullptr);

				pParent->GetChild()->SetPrevSibling(pInNode);
				pParent->GetChild()->SetReverse(pInNode);
				pParent->SetForward(pInNode);

				pInNode->SetPrevSibling(nullptr);
				pInNode->SetNextSibling(pParent->GetChild());
				pInNode->SetParent(pParent);
				pInNode->SetForward(pParent->GetChild());
				pInNode->SetReverse(pParent);

				pParent->SetChild(pInNode);
			}

			const int nodeDepth = GetNodeDepth(pInNode);

			if (nodeDepth > treeDepth) {
				mInfo.currNumLevels += 1;// New level
			}

			mInfo.maxNumLevels = mInfo.maxNumLevels > mInfo.currNumLevels ? mInfo.maxNumLevels : mInfo.currNumLevels;// Could have a new max
			mInfo.maxNumNodes = mInfo.maxNumNodes > mInfo.currNumNodes ? mInfo.maxNumNodes : mInfo.currNumNodes;// Could have a new max
		}
	}


	// Remove
	void PCSTree::Remove(PCSNode* const pInNode)
	{
		assert(pInNode != nullptr);
		RemoveHelper(pInNode);
	}

	void PCSTree::RemoveHelper(PCSNode* const pInNode)
	{
		if (pInNode == nullptr) { return; }
		assert(pInNode != nullptr);

		// Descend into children...we want to delete all children first
		while (pInNode->GetChild() != nullptr) {
			RemoveHelper(pInNode->GetChild());
		}

		// Now finally remove node itself, fix up tree
		assert(pInNode->GetChild() == nullptr);

		if (pInNode->GetParent() != nullptr) {
			if (pInNode->GetParent()->GetChild() == pInNode) {
				assert(pInNode->GetPrevSibling() == nullptr);

				pInNode->GetParent()->SetForward(pInNode->GetForward());
				//if (pInNode->GetForward() != nullptr) { pInNode->GetForward()->SetReverse(pInNode->GetReverse()); }

				pInNode->GetParent()->SetChild(pInNode->GetNextSibling());
			}
		}
		else {
			assert(pRoot == pInNode);// Removing root itself
			assert(pInNode->GetParent() == nullptr);

			mInfo.currNumNodes = 0;
			mInfo.currNumLevels = 0;

			pRoot = nullptr;
			return;
		}

		if (pInNode->GetPrevSibling() != nullptr) {
			pInNode->GetPrevSibling()->SetNextSibling(pInNode->GetNextSibling());
		}
		if (pInNode->GetNextSibling() != nullptr) {
			pInNode->GetNextSibling()->SetPrevSibling(pInNode->GetPrevSibling());
		}

		if (pInNode->GetReverse() != nullptr) { 
			pInNode->GetReverse()->SetForward(pInNode->GetForward());

			// If pInNode's reverse != nullptr (which should ALWAYS be the case except for when we are deleting the root itself) AND pInNode->GetForward() == nullptr...
			// which means it is the last node in the forward iterator...then we know we can simply set root's reverse ptr to pInNode->GetReverse()...
			if (pInNode->GetForward() == nullptr) {
				pRoot->SetReverse(pInNode->GetReverse());
				if (pRoot->GetReverse() == pRoot) { pRoot->SetReverse(nullptr); }// Don't want a self-cycle
			}
		}
		if (pInNode->GetForward() != nullptr) { pInNode->GetForward()->SetReverse(pInNode->GetReverse()); }

		mInfo.currNumNodes -= 1;
		mInfo.currNumLevels = GetMaxDepth(pRoot);

		pInNode->SetPrevSibling(nullptr);
		pInNode->SetNextSibling(nullptr);

		pInNode->SetForward(nullptr);
		pInNode->SetReverse(nullptr);

		pInNode->SetParent(nullptr);
	}

	// get tree info
	void PCSTree::GetInfo(Info& info)
	{
		info = mInfo;
	}

	// Might be nice to have a helper function that can grab width of the tree so I can print things nicely
	void PCSTree::Print() const
	{
		// I'll use PrintSiblings to just print out each level for the tree
		PCSNode* pCurr = pRoot;
		while (pCurr != nullptr) {
			pCurr->PrintSiblings();
			if (pCurr->GetChild() != nullptr) {
				Trace::out("\n");
			}
			pCurr = pCurr->GetChild();
		}
	}

	int PCSTree::GetMaxDepth(const PCSNode* const pNode) const
	{
		int maxDepth = 0;
		GetMaxDepthHelper(pNode, maxDepth);
		return maxDepth;
	}

	int PCSTree::GetMaxDepthHelper(const PCSNode* const pNode, int& maxDepth) const
	{
		if (pNode == nullptr) { return 0; }
		assert(pNode != nullptr);

		int currDepth = 0;// Current level depth, comparing depth of all siblings

		const PCSNode* pCurr = pNode;
		while (pCurr != nullptr) {
			const int depth = GetMaxDepthHelper(pCurr->GetChild(), maxDepth) + 1;

			currDepth = currDepth > depth ? currDepth : depth;// Take largest depth among all siblings

			pCurr = pCurr->GetNextSibling();
		}

		maxDepth = maxDepth > currDepth ? maxDepth : currDepth;
		return currDepth;
	}

	int PCSTree::GetNodeDepth(const PCSNode* const pNode) const
	{
		if (pNode == nullptr) { return 0; }
		assert(pNode != nullptr);

		int depth = 0;

		const PCSNode* pCurr = pNode;
		while (pCurr != nullptr) {
			++depth;
			pCurr = pCurr->GetParent();
		}

		return depth;
	}

}

// ---  End of File ---
