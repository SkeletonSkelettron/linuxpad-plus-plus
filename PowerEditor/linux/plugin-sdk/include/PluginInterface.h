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

// Notepad++ Linux plugin SDK: PluginInterface.h of Notepad++. Notepad_plus_msgs.h of the SDK
// first: the one next to PluginInterface.h would be found before it.
#pragma once

#include <commctrl.h> // the PluginInterface.h of older Notepad++ versions included it
#include <Notepad_plus_msgs.h>
#include_next <PluginInterface.h>

// the name of menuItemSize in the PluginInterface.h of older Notepad++ versions
constexpr int nbChar = menuItemSize;
