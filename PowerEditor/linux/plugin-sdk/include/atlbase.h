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

// Notepad++ Linux plugin SDK: part of <windows.h>.
#pragma once
#include <windows.h>
#include <shlwapi.h> // like ATL, through atlcore.h

#ifndef RC_INVOKED
#include <string>
// the string conversions of ATL (atlconv.h): narrow strings are UTF-8 here. The results are temporaries, valid until the
// end of the statement (ATL keeps them on the stack of the function): use them in one expression.
namespace npp_atl
{
	inline std::string w2a(const wchar_t* w)
	{
		if (!w)
			return std::string();
		const int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
		std::string s(n > 0 ? n - 1 : 0, '\0');
		if (n > 1)
			WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
		return s;
	}
	inline std::wstring a2w(const char* a)
	{
		if (!a)
			return std::wstring();
		const int n = MultiByteToWideChar(CP_UTF8, 0, a, -1, nullptr, 0);
		std::wstring s(n > 0 ? n - 1 : 0, L'\0');
		if (n > 1)
			MultiByteToWideChar(CP_UTF8, 0, a, -1, s.data(), n);
		return s;
	}
}
#ifndef USES_CONVERSION
#define USES_CONVERSION ((void)0)
#define W2A(w) const_cast<LPSTR>(npp_atl::w2a(w).c_str())
#define A2W(a) const_cast<LPWSTR>(npp_atl::a2w(a).c_str())
#define W2CA(w) npp_atl::w2a(w).c_str()
#define A2CW(a) npp_atl::a2w(a).c_str()
#define T2A W2A
#define A2T A2W
#define T2CA W2CA
#define A2CT A2CW
#define W2T(w) (w)
#define T2W(t) (t)
#define CT2A(w) npp_atl::w2a(w).c_str()
#define CA2T(a) npp_atl::a2w(a).c_str()
#define CW2A(w) npp_atl::w2a(w).c_str()
#define CA2W(a) npp_atl::a2w(a).c_str()
#endif
#endif
