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

// Notepad++ Linux plugin SDK, npp_win32 library: the resources of the .rc file of
// the plugin (tools/rc2cpp.py). FindResource / LoadResource / LockResource of a
// dialog give a DLGTEMPLATE that CreateDialogIndirectParam takes back (the RTL dialogs
// of the plugin template).

#include <cstring>
#include <deque>
#include <string>
#include <vector>

#include "W32Internal.h"

namespace w32
{
	namespace
	{
		std::vector<const NppRcResources*>& registry()
		{
			static std::vector<const NppRcResources*> r;
			return r;
		}

		bool sameName(const wchar_t* a, LPCWSTR name, int id)
		{
			if (isIntResource(name))
				return id >= 0 && id == intResource(name);
			if (!name)
				return false;
			// "#123" names an id too
			if (name[0] == L'#')
				return id == static_cast<int>(std::wcstol(name + 1, nullptr, 10));
			return a && wcscasecmp(a, name) == 0;
		}

		// a template in memory: DLGTEMPLATE and the dialog it stands for
		struct MemTemplate
		{
			DLGTEMPLATE header;
			unsigned int magic;
			const NppRcDialog* dialog;
		};

		struct ResHandle
		{
			unsigned int magic = 0x4E505053u; // "NPPS"
			const NppRcDialog* dialog = nullptr;
			const NppRcData* data = nullptr;
			MemTemplate tmpl{};
		};
	}

	const NppRcDialog* findDialog(LPCWSTR name)
	{
		for (const NppRcResources* r : registry())
		{
			for (int i = 0; i < r->dialogCount; ++i)
			{
				if (sameName(r->dialogs[i].name, name, r->dialogs[i].id))
					return &r->dialogs[i];
			}
		}
		return nullptr;
	}

	namespace
	{
		// a dialog template a plugin wrote in memory, as the NppRcDialog of the SDK
		struct ParsedDialog
		{
			std::deque<std::wstring> strings; // stable addresses
			std::vector<NppRcControl> controls;
			NppRcDialog dialog{};
		};

		// kept: the dialogs read their template while they live, and plugins make few of them
		std::deque<ParsedDialog>& parsedDialogs()
		{
			static auto* dialogs = new std::deque<ParsedDialog>;
			return *dialogs;
		}

		const wchar_t* classOfAtom(int atom)
		{
			switch (atom)
			{
				case 0x0080: return L"Button";
				case 0x0081: return L"Edit";
				case 0x0082: return L"Static";
				case 0x0083: return L"ListBox";
				case 0x0084: return L"ScrollBar";
				case 0x0085: return L"ComboBox";
				default: return L"Static";
			}
		}

		// DLGTEMPLATE or DLGTEMPLATEEX followed by its items, the layout of Windows: WORD ordinals (0xFFFF and the
		// number), and strings of wchar_t as the plugin wrote them (4 bytes each here); a menu or a class of WORD 0 is
		// none; the items start at a multiple of 4 bytes
		const NppRcDialog* parseBinaryTemplate(LPCDLGTEMPLATE t)
		{
			const BYTE* p = reinterpret_cast<const BYTE*>(t);
			auto word = [&p] { WORD v; std::memcpy(&v, p, sizeof(v)); p += sizeof(v); return v; };
			auto dword = [&p] { DWORD v; std::memcpy(&v, p, sizeof(v)); p += sizeof(v); return v; };
			auto shrt = [&p] { short v; std::memcpy(&v, p, sizeof(v)); p += sizeof(v); return v; };
			auto wstr = [&p]
			{
				std::wstring s;
				for (;;)
				{
					wchar_t c;
					std::memcpy(&c, p, sizeof(c));
					p += sizeof(c);
					if (!c || s.size() > 65535)
						break;
					s += c;
				}
				return s;
			};
			auto szOrOrd = [&](bool zeroWordIsNone, int* ordinal, std::wstring* s)
			{
				WORD w;
				std::memcpy(&w, p, sizeof(w));
				if (w == 0xFFFF)
				{
					p += sizeof(w);
					*ordinal = word();
				}
				else if (w == 0 && zeroWordIsNone)
					p += sizeof(w);
				else
					*s = wstr();
			};
			auto align = [&p]
			{
				uintptr_t a = reinterpret_cast<uintptr_t>(p);
				a = (a + 3) & ~static_cast<uintptr_t>(3);
				p = reinterpret_cast<const BYTE*>(a);
			};

			ParsedDialog& pd = parsedDialogs().emplace_back();
			NppRcDialog& dlg = pd.dialog;
			WORD version, signature;
			std::memcpy(&version, p, sizeof(version));
			std::memcpy(&signature, p + 2, sizeof(signature));
			const bool ex = (version == 1 && signature == 0xFFFF);
			int count = 0;
			if (ex)
			{
				p += 4;
				dword(); // helpID
				dlg.exStyle = dword();
				dlg.style = dword();
			}
			else
			{
				dlg.style = dword();
				dlg.exStyle = dword();
			}
			count = word();
			dlg.x = shrt();
			dlg.y = shrt();
			dlg.cx = shrt();
			dlg.cy = shrt();
			int menu = 0, cls = 0, titleId = 0;
			std::wstring menuName, className, title;
			szOrOrd(true, &menu, &menuName);
			szOrOrd(true, &cls, &className);
			szOrOrd(false, &titleId, &title);
			dlg.id = -1;
			dlg.name = nullptr;
			dlg.menuId = menu;
			dlg.caption = pd.strings.emplace_back(title).c_str();
			dlg.fontName = nullptr;
			dlg.fontSize = 0;
			dlg.fontWeight = 400;
			dlg.fontItalic = false;
			if (dlg.style & DS_SETFONT)
			{
				dlg.fontSize = word();
				if (ex)
				{
					dlg.fontWeight = word();
					dlg.fontItalic = *p != 0;
					p += 2; // italic, charset
				}
				dlg.fontName = pd.strings.emplace_back(wstr()).c_str();
			}
			pd.controls.reserve(static_cast<size_t>(count));
			for (int i = 0; i < count; ++i)
			{
				align();
				NppRcControl c{};
				if (ex)
				{
					dword(); // helpID
					c.exStyle = dword();
					c.style = dword();
				}
				else
				{
					c.style = dword();
					c.exStyle = dword();
				}
				c.x = shrt();
				c.y = shrt();
				c.cx = shrt();
				c.cy = shrt();
				c.id = ex ? static_cast<int>(dword()) : static_cast<int>(word());
				int atom = 0, textId = 0;
				std::wstring itemClass, text;
				szOrOrd(false, &atom, &itemClass);
				szOrOrd(false, &textId, &text);
				c.className = pd.strings.emplace_back(atom ? std::wstring(classOfAtom(atom)) : itemClass).c_str();
				c.text = pd.strings.emplace_back(text).c_str();
				c.textId = textId ? textId : -1;
				const WORD extra = word(); // creation data: its size counts this WORD in a DLGTEMPLATE
				p += ex ? extra : (extra > 2 ? extra - 2 : 0);
				pd.controls.push_back(c);
			}
			dlg.controls = pd.controls.data();
			dlg.count = count;
			return &dlg;
		}
	}

	const NppRcDialog* dialogOfTemplate(LPCDLGTEMPLATE t)
	{
		if (!t)
			return nullptr;
		const auto* m = reinterpret_cast<const MemTemplate*>(t);
		if (m->magic == 0x4E505054u) // "NPPT": a template of the SDK (LoadResource of a dialog of the .rc)
			return m->dialog;
		return parseBinaryTemplate(t);
	}

	const NppRcMenu* findMenu(LPCWSTR name)
	{
		for (const NppRcResources* r : registry())
		{
			for (int i = 0; i < r->menuCount; ++i)
			{
				if (sameName(r->menus[i].name, name, r->menus[i].id))
					return &r->menus[i];
			}
		}
		return nullptr;
	}

	const NppRcAccelTable* findAccel(LPCWSTR name)
	{
		for (const NppRcResources* r : registry())
		{
			for (int i = 0; i < r->accelCount; ++i)
			{
				if (sameName(r->accels[i].name, name, r->accels[i].id))
					return &r->accels[i];
			}
		}
		return nullptr;
	}

	const NppRcData* findData(LPCWSTR name, LPCWSTR type)
	{
		for (const NppRcResources* r : registry())
		{
			for (int i = 0; i < r->dataCount; ++i)
			{
				const NppRcData& d = r->data[i];
				if (!sameName(d.name, name, d.id))
					continue;
				if (type && isIntResource(type))
				{
					const int t = intResource(type);
					const int dt = (d.type == IMAGE_ICON) ? 14 : (d.type == IMAGE_BITMAP ? 2 : (d.type == IMAGE_CURSOR ? 12 : d.type));
					if (t == dt || (t == 3 && d.type == IMAGE_ICON) || (t == 1 && d.type == IMAGE_CURSOR))
						return &d;
					continue;
				}
				if (type && (!d.typeName || wcscasecmp(d.typeName, type) != 0))
					continue;
				return &d;
			}
		}
		return nullptr;
	}

	const NppRcData* findImage(LPCWSTR name, int type)
	{
		const NppRcData* fallback = nullptr;
		for (const NppRcResources* r : registry())
		{
			for (int i = 0; i < r->dataCount; ++i)
			{
				const NppRcData& d = r->data[i];
				if (!sameName(d.name, name, d.id))
					continue;
				if (d.type == type)
					return &d;
				if (!fallback && (d.typeName != nullptr || d.type == IMAGE_ICON || d.type == IMAGE_BITMAP))
					fallback = &d; // a PNG resource loaded as an icon or a bitmap
			}
		}
		return fallback;
	}

	const NppRcString* findString(int id)
	{
		for (const NppRcResources* r : registry())
		{
			for (int i = 0; i < r->stringCount; ++i)
			{
				if (r->strings[i].id == id)
					return &r->strings[i];
			}
		}
		return nullptr;
	}

	const NppRcVersion* versionInfo()
	{
		for (const NppRcResources* r : registry())
		{
			if (r->version)
				return r->version;
		}
		return nullptr;
	}
}

void nppRegisterResources(const NppRcResources* res)
{
	if (res)
		w32::registry().push_back(res);
}

using namespace w32;

HRSRC FindResourceW(HMODULE, LPCWSTR name, LPCWSTR type)
{
	if (isIntResource(type) && intResource(type) == 5) // RT_DIALOG
	{
		const NppRcDialog* d = findDialog(name);
		if (!d)
			return nullptr;
		auto* h = new ResHandle;
		h->dialog = d;
		h->tmpl.header.style = d->style;
		h->tmpl.header.dwExtendedStyle = d->exStyle;
		h->tmpl.header.cdit = static_cast<WORD>(d->count);
		h->tmpl.header.x = d->x;
		h->tmpl.header.y = d->y;
		h->tmpl.header.cx = d->cx;
		h->tmpl.header.cy = d->cy;
		h->tmpl.magic = 0x4E505054u;
		h->tmpl.dialog = d;
		return h;
	}
	const NppRcData* d = findData(name, type);
	if (!d)
		return nullptr;
	auto* h = new ResHandle;
	h->data = d;
	return h;
}

HRSRC FindResourceExW(HMODULE hModule, LPCWSTR type, LPCWSTR name, WORD)
{
	return FindResourceW(hModule, name, type);
}

HGLOBAL LoadResource(HMODULE, HRSRC res)
{
	return res;
}

LPVOID LockResource(HGLOBAL res)
{
	auto* h = static_cast<ResHandle*>(res);
	if (!h || h->magic != 0x4E505053u)
		return nullptr;
	if (h->dialog)
		return &h->tmpl;
	return const_cast<unsigned char*>(h->data->data);
}

DWORD SizeofResource(HMODULE, HRSRC res)
{
	auto* h = static_cast<ResHandle*>(res);
	if (!h || h->magic != 0x4E505053u)
		return 0;
	if (h->dialog)
		return sizeof(MemTemplate);
	return h->data->size;
}

BOOL FreeResource(HGLOBAL)
{
	return TRUE;
}
