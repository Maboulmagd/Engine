//-----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "PCSTree.h"
#include "PCSNode.h"

namespace Azul
{
	// constructor
	PCSNode::PCSNode() : pParent(nullptr), pChild(nullptr), pNextSibling(nullptr), pPrevSibling(nullptr), pForward(nullptr), pReverse(nullptr)
	{
		memset(pName, 0x0, NAME_SIZE);
	}

	// copy constructor
	PCSNode::PCSNode(const PCSNode& in) : pParent(in.pParent), pChild(in.pChild), pNextSibling(in.pNextSibling), pPrevSibling(in.pPrevSibling), pForward(in.pForward),
		pReverse(in.pReverse)
	{
		SetName(in.pName);
	}

	// Specialize Constructor
	PCSNode::PCSNode(PCSNode* const pInParent, PCSNode* const pInChild, PCSNode* const pInNextSibling, PCSNode* const pInPrevSibling, const char* const pInName)
		: pParent(pInParent), pChild(pInChild), pNextSibling(pInNextSibling), pPrevSibling(pInPrevSibling), pForward(pInChild), pReverse(pInPrevSibling)
	{
		SetName(pInName);
	}

	PCSNode::PCSNode(const char* const pInName) : pParent(nullptr), pChild(nullptr), pNextSibling(nullptr), pPrevSibling(nullptr), pForward(nullptr), pReverse(nullptr)
	{
		SetName(pInName);
	}

	// destructor
	PCSNode::~PCSNode()
	{
	}

	// assignment operator
	PCSNode& PCSNode::operator = (const PCSNode& in)
	{
		pParent = in.pParent;
		pChild = in.pChild;
		pNextSibling = in.pNextSibling;
		pPrevSibling = in.pPrevSibling;

		SetName(in.pName);

		return *this;
	}

	void PCSNode::SetParent(PCSNode* const pIn)
	{
		pParent = pIn;
	}

	void PCSNode::SetChild(PCSNode* const pIn)
	{
		pChild = pIn;
	}

	void PCSNode::SetNextSibling(PCSNode* const pIn)
	{
		pNextSibling = pIn;
	}

	void PCSNode::SetPrevSibling(PCSNode* const pIn)
	{
		pPrevSibling = pIn;
	}

	void PCSNode::SetForward(PCSNode* const pIn)
	{
		pForward = pIn;
	}

	void PCSNode::SetReverse(PCSNode* const pIn)
	{
		pReverse = pIn;
	}

	PCSNode* PCSNode::GetParent(void) const
	{
		return pParent;
	}

	PCSNode* PCSNode::GetChild(void) const
	{
		return pChild;
	}

	PCSNode* PCSNode::GetNextSibling(void) const
	{
		return pNextSibling;
	}

	PCSNode* PCSNode::GetPrevSibling(void) const
	{
		return pPrevSibling;
	}

	PCSNode* PCSNode::GetForward(void) const
	{
		return pForward;
	}

	PCSNode* PCSNode::GetReverse(void) const
	{
		return pReverse;
	}

	PCSNode::Code PCSNode::SetName(const char* const pInName)
	{
		if (pInName == nullptr) {
			return Code::FAIL_NULL_PTR;
		}

		if (strlen(pInName) > NAME_SIZE) {
			memcpy_s(pName, NAME_SIZE, pInName, NAME_SIZE - 1);
		}
		else {
			assert(strlen(pInName) <= NAME_SIZE);
			memcpy_s(pName, NAME_SIZE, pInName, strlen(pInName));
		}

		return Code::SUCCESS;
	}

	PCSNode::Code PCSNode::GetName(char* const pOutBuffer, unsigned int sizeOutBuffer) const
	{
		if (pOutBuffer == nullptr) {
			return Code::FAIL_NULL_PTR;
		}

		memset(pOutBuffer, 0x0, sizeOutBuffer);

		if (strlen(pName) > sizeOutBuffer) {
			memcpy_s(pOutBuffer, sizeOutBuffer, pName, sizeOutBuffer - 1);
		}
		else {
			assert(strlen(pName) <= sizeOutBuffer);
			memcpy_s(pOutBuffer, sizeOutBuffer, pName, strlen(pName));
		}

		return Code::SUCCESS;
	}

	void PCSNode::PrintNode() const
	{
		Trace::out(pName);
	}

	void PCSNode::PrintChildren() const
	{
		const PCSNode* pCurr = GetChild();
		while (pCurr != nullptr) {
			Trace::out(pCurr->pName);
			if (pCurr->GetNextSibling() != nullptr) {
				Trace::out(" -> ");
			}
			pCurr = pCurr->GetNextSibling();
		}
	}

	void PCSNode::PrintSiblings() const
	{
		const PCSNode* pCurr = this;
		while (pCurr != nullptr) {
			Trace::out(pCurr->pName);
			if (pCurr->GetNextSibling() != nullptr) {
				Trace::out(" -> ");
			}
			pCurr = pCurr->GetNextSibling();
		}
	}

	int PCSNode::GetNumSiblings() const
	{
		int numSiblings = 0;

		// Simply count all prev/next siblings, including current PCS node
		PCSNode* curr = GetPrevSibling();
		while (curr != nullptr) {
			++numSiblings;
			curr = curr->GetPrevSibling();
		}

		++numSiblings;// Count this node itself

		curr = GetNextSibling();
		while (curr != nullptr) {
			++numSiblings;
			curr = curr->GetNextSibling();
		}

		return numSiblings;
	}

	int PCSNode::GetNumChildren() const
	{
		int numChildren = 0;

		// Simply count all DIRECT children
		if (GetChild() != nullptr) { numChildren += GetChild()->GetNumSiblings(); }// Includes itself as well...

		return numChildren;
	}

}

// ---  End of File ---
