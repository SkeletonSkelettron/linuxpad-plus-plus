// This file is part of the Linux port of GotoLineCol (GPL v3, see LICENSE).
// The palette of Qt follows the dark mode of LinuxPad++ for every window of the plugins, so the Windows dark mode
// of the plugin (Darkmode/DarkMode.cpp, Darkmode/NppDarkMode.cpp: uxtheme, DWM) is left out. These are the functions
// of NppDarkMode the plugin calls, without colors of their own.

#include "../src/Darkmode/NppDarkMode.h"

namespace NppDarkMode
{
	void initDarkMode() {}
	void queryNPPDarkmode() {}
	bool isEnabled() { return false; }
	bool isWindows10() { return true; } // the DPI functions of Windows 10 (dpiManagerV2)
	void autoSubclassAndThemeChildControls(HWND, bool, bool) {}
	void autoThemeChildControls(HWND) {}
	void setDarkTitleBar(HWND) {}
	void initSysLink(HWND) {}
	LRESULT onCtlColor(HDC) { return 0; }
	LRESULT onCtlColorSofter(HDC) { return 0; }
	LRESULT onCtlColorDarker(HDC) { return 0; }
	LRESULT onCtlColorError(HDC) { return 0; }
	LRESULT onCtlColorSysLink(HDC) { return 0; }
	LRESULT onCtlColorIfEnabled(HDC, bool) { return 0; }
	LRESULT onCtlHiliteIfEnabled(HDC, bool) { return 0; }
	INT_PTR onCtlColorListbox(WPARAM, LPARAM) { return 0; }
}
