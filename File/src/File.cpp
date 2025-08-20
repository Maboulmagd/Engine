//--------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//--------------------------------------------------------------

#include "File.h"

namespace Azul
{
	// holds the directory internally to File.cpp
	static char BaseDir[File::BASE_DIR_SIZE] = {0};
	static bool BaseDirSet = false;

	File::Error File::ClearBaseDir() noexcept
	{
		BaseDirSet = false;
		memset(BaseDir, 0, File::BASE_DIR_SIZE);
		return File::Error::SUCCESS;
	}

	File::Error File::GetBaseDir(char *const pDirOut, size_t DirOutSize) noexcept
	{
		if (pDirOut == nullptr) {
			return File::Error::BASE_DIR_NULLPTR_FAIL;
		}

		if (DirOutSize < File::BASE_DIR_SIZE) {
			return File::Error::BASE_DIR_INSUFFICIENT_SPACE_FAIL;
		}

		memcpy_s(pDirOut, DirOutSize, BaseDir, File::BASE_DIR_SIZE);

		return File::Error::SUCCESS;
	}

	File::Error File::SetBaseDir(const char *const pDir) noexcept
	{
		if (pDir == nullptr) {
			return File::Error::BASE_DIR_NULLPTR_FAIL;
		}

		if (strlen(pDir) > File::BASE_DIR_SIZE) {
			return File::Error::BASE_DIR_INSUFFICIENT_SPACE_FAIL;
		}

		BaseDirSet = true;

		//strcpy_s(BaseDir, pDir);
		memcpy_s(&BaseDir, File::BASE_DIR_SIZE, pDir, strlen(pDir));

		return File::Error::SUCCESS;
	}

	bool File::IsHandleValid(File::Handle fh) noexcept
	{
		if (fh == INVALID_HANDLE_VALUE) {
			return false;
		}

		DWORD handleValid = GetFileType(fh);
		if (handleValid == FILE_TYPE_UNKNOWN) {
			const DWORD lastError = GetLastError();
			if (lastError == ERROR_INVALID_HANDLE) {
				return false;
			}

			assert(lastError == NO_ERROR);
			return true;
		}

		assert(handleValid == FILE_TYPE_CHAR || handleValid == FILE_TYPE_DISK);// Make sure it is not a socket/pipe, and also not a remote file.

		return true;
	}

	File::Error File::Open(File::Handle &fh, const char *const fileName, File::Mode mode, bool UseBaseAddr) noexcept
	{
		// Make sure we have a good filename
		if (fileName == nullptr) {
			return File::Error::OPEN_FILENAME_FAIL;
		}

		DWORD inMode = 0;
		switch (mode) {
		case File::Mode::READ: {
			inMode = GENERIC_READ;
			break;
		}
		case File::Mode::WRITE: {
			inMode = GENERIC_WRITE;
			break;
		}
		case File::Mode::READ_WRITE: {
			inMode = GENERIC_READ | GENERIC_WRITE;
			break;
		}
		default:
			assert(false);
		}

		if (UseBaseAddr) {
			// Make sure we have a valid base dir
			if (!BaseDirSet) {
				return File::Error::OPEN_BASE_DIR_FAIL;
			}
			assert(BaseDirSet);
			
			// Prepend base dir address to fileName
			const uint32_t newFileNameLen = File::BASE_DIR_SIZE + strlen(fileName) + 1;
			char* newFileName = new char[newFileNameLen];
			
			memcpy_s(newFileName, newFileNameLen, BaseDir, strlen(BaseDir));
			memcpy_s(newFileName + strlen(BaseDir), newFileNameLen - strlen(BaseDir), fileName, strlen(fileName) + 1);

			fh = CreateFileA(newFileName, inMode, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);// Always create the file (if it doesn't already exist), and then open it.
			if (fh == INVALID_HANDLE_VALUE) {
				delete[] newFileName;// Don't forget to reclaim memory
				return File::Error::OPEN_FAIL;
			}
			assert(IsHandleValid(fh));

			delete[] newFileName;
		}
		else {
			assert(!UseBaseAddr);

			fh = CreateFileA(fileName, inMode, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);// Always create the file (if it doesn't already exist), and then open it.
			if (fh == INVALID_HANDLE_VALUE) {
				return File::Error::OPEN_FAIL;
			}
			assert(IsHandleValid(fh));
		}

		return File::Error::SUCCESS;
	}

	File::Error File::Close(File::Handle& fh) noexcept
	{
		// First we need to check if handle is even valid...
		bool handleValid = IsHandleValid(fh);
		if (!handleValid) {
			return File::Error::CLOSE_FAIL;
		}
		assert(handleValid);

		BOOL closed = CloseHandle(fh);
		if (closed == 0) {
			return File::Error::CLOSE_FAIL;
		}

		// Set the handle to a special value to indicate it's closed
		fh = INVALID_HANDLE_VALUE;

		return File::Error::SUCCESS;
	}

	File::Error File::Write(File::Handle fh, const void *const buffer, const DWORD inSize) noexcept
	{
		// First let's make sure we have a good handle
		bool handleValid = IsHandleValid(fh);
		if (!handleValid) {
			return File::Error::WRITE_FAIL;
		}
		//assert(fh == GENERIC_WRITE || fh == GENERIC_READ | GENERIC_WRITE);// Make sure we have write or read/write access...would need to store accessMode to do this...

		// Now let's check buffer is valid
		if (buffer == nullptr) {
			return File::Error::WRITE_FAIL;
		}
		assert(buffer != nullptr);

		//LPDWORD numOfBytesWritten;
		BOOL writtenFile = WriteFile(fh, buffer, inSize, nullptr, nullptr);
		if (writtenFile == 0) {
			return File::Error::WRITE_FAIL;
		}
		assert(writtenFile != 0);

		return File::Error::SUCCESS;
	}

	File::Error File::Read(File::Handle fh, void *const buffer, const DWORD inSize) noexcept
	{
		// First let's make sure we have a good handle
		bool handleValid = IsHandleValid(fh);
		if (!handleValid) {
			return File::Error::READ_FAIL;
		}
		//assert(fh == GENERIC_READ || fh == GENERIC_READ | GENERIC_WRITE);// Make sure we have read or read/write access...would need to store accessMode to do this...

		// Now let's check buffer is valid
		if (buffer == nullptr) {
			return File::Error::READ_FAIL;
		}
		assert(buffer != nullptr);

		// Perform the read operation
		DWORD bytesRead;
		BOOL readFile = ReadFile(fh, buffer, inSize, &bytesRead, nullptr);
		if (readFile == 0) {
			return File::Error::READ_FAIL;
		}

		// Check if the number of bytes read matches the expected size
		if (bytesRead != inSize) {
			return File::Error::READ_FAIL;
		}

		return File::Error::SUCCESS;
	}

	File::Error File::Seek(File::Handle fh, File::Position location, int offset) noexcept
	{
		// First let's make sure we have a good handle
		bool handleValid = IsHandleValid(fh);
		if (!handleValid) {
			return File::Error::SEEK_FAIL;
		}

		DWORD inMoveMethod = 0;
		switch (location) {
		case File::Position::BEGIN: {
			inMoveMethod = FILE_BEGIN;
			break;
		}
		case File::Position::CURRENT: {
			inMoveMethod = FILE_CURRENT;
			break;
		}
		case File::Position::END: {
			inMoveMethod = FILE_END;
			break;
		}
		default:
			assert(false);
		}

		LONG liOffset = LONG();
		liOffset = offset;
		DWORD fileSeeked = SetFilePointer(fh, liOffset, NULL, inMoveMethod);

		const DWORD lastError = GetLastError();
		if (fileSeeked == INVALID_SET_FILE_POINTER && lastError != NO_ERROR) {
			return File::Error::SEEK_FAIL;
		}
		assert((fileSeeked != INVALID_SET_FILE_POINTER) || (lastError == NO_ERROR));

		return File::Error::SUCCESS;
	}

	File::Error File::Tell(File::Handle fh, DWORD& offset) noexcept
	{
		// First let's make sure we have a good handle
		bool handleValid = IsHandleValid(fh);
		if (!handleValid) {
			return File::Error::TELL_FAIL;
		}

		LONG liOffset = 0;// Use 0 to indicate that we don't move file pointer at all.
		DWORD fileTelled = SetFilePointer(fh, liOffset, NULL, FILE_CURRENT);
		
		const DWORD lastError = GetLastError();
		if (fileTelled == INVALID_SET_FILE_POINTER && lastError != NO_ERROR) {
			return File::Error::TELL_FAIL;
		}
		assert((fileTelled != INVALID_SET_FILE_POINTER) || (lastError == NO_ERROR));

		offset = fileTelled;
		return File::Error::SUCCESS;
	}

	File::Error File::Flush(File::Handle fh) noexcept
	{
		// First let's make sure we have a good handle
		bool handleValid = IsHandleValid(fh);
		if (!handleValid) {
			return File::Error::FLUSH_FAIL;
		}
		//assert(fh == GENERIC_WRITE || fh == GENERIC_READ | GENERIC_WRITE);// Make sure we have write or read/write access...would need to store accessMode to do this...

		BOOL fileFlushed = FlushFileBuffers(fh);
		if (fileFlushed == 0) {
			return File::Error::FLUSH_FAIL;
		}
		assert(fileFlushed != 0);

		return File::Error::SUCCESS;
	}

}

// --- End of File ---
