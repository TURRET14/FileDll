#include "Header.h"
#include <Windows.h>

BOOL ProcessFile(CHAR* FileName) {
	HANDLE OpenedFile = CreateFile(FileName, GENERIC_READ, NULL, NULL, OPEN_EXISTING, NULL, NULL);
	if (OpenedFile) {
		HANDLE CreatedFile = CreateFile("EditedFile.txt", GENERIC_WRITE, NULL, NULL, CREATE_ALWAYS, NULL, NULL);
		if (CreatedFile) {
			CHAR FirstSymbol;
			ULONG NumberOfBytesRead = 0;
			CHAR Buffer[1];
			if (ReadFile(OpenedFile, Buffer, 1, &NumberOfBytesRead, NULL) && NumberOfBytesRead > 0) {
				FirstSymbol = Buffer[0];
			}
			else {
				CloseHandle(OpenedFile);
				CloseHandle(CreatedFile);
				return false;
			}
			SetFilePointer(OpenedFile, 0, 0, FILE_BEGIN);
			while (ReadFile(OpenedFile, Buffer, 1, &NumberOfBytesRead, NULL) && NumberOfBytesRead > 0) {
				ULONG Written;
				if (Buffer[0] == ' ') {
					if (!(WriteFile(CreatedFile, &FirstSymbol, 1, &Written, NULL) && Written > 0)) {
						CloseHandle(OpenedFile);
						CloseHandle(CreatedFile);
						return false;
					}
				}
				else {
					if (!(WriteFile(CreatedFile, Buffer, 1, &Written, NULL) && Written > 0)) {
						CloseHandle(OpenedFile);
						CloseHandle(CreatedFile);
						return false;
					}
				}
			}

			CloseHandle(OpenedFile);
			CloseHandle(CreatedFile);
			if (DeleteFile(FileName) && MoveFile("EditedFile.txt", FileName)) {
				return true;
			}
			else {
				return false;
			}
		}
		else {
			CloseHandle(OpenedFile);
			CloseHandle(CreatedFile);
			return false;
		}
	}
	else {
		CloseHandle(OpenedFile);
		return false;
	}
}

BOOL ProcessFileInMemory(CHAR* FileName) {
	HANDLE OpenedFile = CreateFile(FileName, GENERIC_READ, NULL, NULL, OPEN_EXISTING, NULL, NULL);
	if (OpenedFile) {
		HANDLE CreatedFile = CreateFile("EditedFile.txt", GENERIC_READ | GENERIC_WRITE, NULL, NULL, CREATE_ALWAYS, NULL, NULL);
		if (CreatedFile) {
			ULONG OpenedFileSize = GetFileSize(OpenedFile, NULL);
			HANDLE OpenedFileMapping = CreateFileMapping(OpenedFile, NULL, PAGE_READONLY, NULL, OpenedFileSize, NULL);
			if (OpenedFileMapping == NULL) {
				CloseHandle(OpenedFile);
				CloseHandle(CreatedFile);
				CloseHandle(OpenFileMapping);
				return false;
			}
			CHAR* ViewOfOpenedFile = (CHAR*)MapViewOfFile(OpenedFileMapping, FILE_MAP_READ, 0, 0, OpenedFileSize);
			CHAR FirstSymbol;
			if (OpenedFileSize > 0) {
				FirstSymbol = ViewOfOpenedFile[0];
			}
			else {
				CloseHandle(OpenedFile);
				CloseHandle(CreatedFile);
				CloseHandle(OpenFileMapping);
				UnmapViewOfFile(ViewOfOpenedFile);
				return false;
			}
			HANDLE CreatedFileMapping = CreateFileMapping(CreatedFile, NULL, PAGE_READWRITE, NULL, OpenedFileSize, NULL);
			if (CreateFileMapping == NULL) {
				CloseHandle(OpenedFile);
				CloseHandle(CreatedFile);
				CloseHandle(OpenFileMapping);
				UnmapViewOfFile(ViewOfOpenedFile);
				CloseHandle(CreatedFileMapping);
				return false;
			}
			CHAR* ViewOfCreatedFile = (CHAR*)MapViewOfFile(CreatedFileMapping, FILE_MAP_WRITE, 0, 0, OpenedFileSize);
			for (INT Count = 0; Count < OpenedFileSize; Count = Count + 1) {
				if (ViewOfOpenedFile[Count] == ' ') {
					ViewOfCreatedFile[Count] = FirstSymbol;
				}
				else {
					ViewOfCreatedFile[Count] = ViewOfOpenedFile[Count];
				}
			}

			UnmapViewOfFile(ViewOfOpenedFile);
			UnmapViewOfFile(ViewOfCreatedFile);
			CloseHandle(OpenedFileMapping);
			CloseHandle(CreatedFileMapping);
			CloseHandle(OpenedFile);
			CloseHandle(CreatedFile);
			if (DeleteFile(FileName)) {
				if (MoveFile("EditedFile.txt", FileName)) {
					return true;
				}
				else {
					return false;
				}
			}
			else {
				return false;
			}
		}
		else {
			return false;
		}
	}
	else {
		return false;
	}
}