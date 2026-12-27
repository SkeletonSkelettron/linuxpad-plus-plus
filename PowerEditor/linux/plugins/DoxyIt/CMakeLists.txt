# DoxyIt (https://github.com/dail8859/DoxyIt), GPL v2 (LICENSE).
# Source revision 8c251ad6ee8eef6aef2d5b4cad73017c42a87450.
npp_add_plugin(DoxyIt DLLMAIN
	src/DoxyIt.cpp src/JumpLocations.cpp src/PluginDefinition.cpp src/Dialogs/AboutDialog.cpp src/Dialogs/Hyperlinks.cpp src/Dialogs/SettingsDialog.cpp src/Dialogs/StaticDialog.cpp src/Parsers/C_Parser.cpp src/Parsers/Null_Parser.cpp src/Parsers/Parsers.cpp src/Parsers/Python_Parser.cpp src/Utilities/Utils.cpp src/Utilities/trex.cpp
	RC src/Dialogs/resource.rc)
target_include_directories(DoxyIt PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/src/Dialogs" "${CMAKE_CURRENT_SOURCE_DIR}/src/Parsers" "${CMAKE_CURRENT_SOURCE_DIR}/src/Utilities")
