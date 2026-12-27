// This file is part of Notepad++ project
// Copyright (C)2026 Notepad++ Linux port contributors
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// at your option any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.


// Notepad++ Linux plugin SDK: the names of the user (GetUserNameEx of Secur32.dll): the account of the system.
#pragma once
#include <windows.h>
#ifndef RC_INVOKED
typedef enum
{
	NameUnknown = 0,
	NameFullyQualifiedDN = 1,
	NameSamCompatible = 2,
	NameDisplay = 3,
	NameUniqueId = 6,
	NameCanonical = 7,
	NameUserPrincipal = 8,
	NameCanonicalEx = 9,
	NameServicePrincipal = 10,
	NameDnsDomain = 12,
	NameGivenName = 13,
	NameSurname = 14
} EXTENDED_NAME_FORMAT, *PEXTENDED_NAME_FORMAT;
// NameDisplay: the full name of the account (GECOS), else its login; NameSamCompatible: "host\login"; size: in the
// size of the buffer, out the length written (FALSE with ERROR_MORE_DATA and the size needed when it is too small)
BOOLEAN GetUserNameExW(EXTENDED_NAME_FORMAT format, LPWSTR name, ULONG* size);
BOOLEAN GetUserNameExA(EXTENDED_NAME_FORMAT format, LPSTR name, ULONG* size); // UTF-8
#define GetUserNameEx GetUserNameExW
#endif
