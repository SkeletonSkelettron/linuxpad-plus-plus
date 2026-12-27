# GotoLineCol (https://github.com/shriprem/Goto-Line-Col-NPP-Plugin), GPL v3 (LICENSE).
# Source revision 02c3b9db831dcf57110f59a57b427e89e221ffd4. Without its Windows dark mode (src/Darkmode/DarkMode.cpp,
# NppDarkMode.cpp): linux/NppDarkModeLinux.cpp, the palette of Qt follows LinuxPad++.
npp_add_plugin(GotoLineCol DLLMAIN
	linux/NppDarkModeLinux.cpp src/CommandLineOptions.cpp src/GotoLineColMain.cpp src/NameBlocks.cpp src/PluginDefinition.cpp src/PreferencesIO.cpp src/Utils.cpp src/Darkmode/NPP_Plugin_Darkmode.cpp src/Dialogs/AboutDialog.cpp src/Dialogs/GoToLineColPanel.cpp src/Dialogs/PreferencesDialog.cpp src/NPP/StaticDialog.cpp src/NPP/dpiManagerV2.cpp
	RC src/Resources/AboutUI.rc src/Resources/GoToLineColUI.rc src/Resources/GotoLineColPlugin.rc)
target_include_directories(GotoLineCol PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/src/Darkmode" "${CMAKE_CURRENT_SOURCE_DIR}/src/Dialogs" "${CMAKE_CURRENT_SOURCE_DIR}/src/NPP" "${CMAKE_CURRENT_SOURCE_DIR}/src/Resources")
# the names of the characters and their blocks, next to the plugin (src/UnicodeData of the upstream source)
foreach(_file UnicodeBlocks.csv UnicodeData.ini)
	configure_file("${CMAKE_CURRENT_SOURCE_DIR}/data/${_file}" "${CMAKE_BINARY_DIR}/lib/linuxpad++/plugins/GotoLineCol/${_file}" COPYONLY)
	install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/data/${_file}" DESTINATION "lib/linuxpad++/plugins/GotoLineCol")
endforeach()
