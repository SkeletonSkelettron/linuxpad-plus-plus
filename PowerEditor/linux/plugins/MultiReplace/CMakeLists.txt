# MultiReplace (https://github.com/daddel80/notepadpp-multireplace), GPL v3 (license.txt); Lua 5.4 (src/lua, MIT),
# ExprTk (src/exprtk, MIT).
# Source revision a9d61b5f745739323f9bfc350f1afb538f47f5a1. The sources of vs.proj/MultiReplace.vcxproj (without
# the tests of src/tests and the standalone lua.c/luac.c).
npp_add_plugin(MultiReplace DLLMAIN
	src/AboutDialog.cpp src/ColumnTabs.cpp src/ConfigManager.cpp src/CsvDocState.cpp src/CsvListFormat.cpp src/DialogFreeze.cpp src/DirectoryWalk.cpp src/DPIManager.cpp src/DropTarget.cpp src/Encoding.cpp src/engine/EngineFactory.cpp src/engine/ExprTkEngine.cpp src/engine/Iformulaengine.cpp src/engine/LuaEngine.cpp src/exprtk/DateParse.cpp src/exprtk/EcmdParser.cpp src/exprtk/ExprTkPatternParser.cpp src/exprtk/FormatSpec.cpp src/exprtk/MatchHistoryAnalysis.cpp src/exprtk/MatchHistory.cpp src/exprtk/NumberParse.cpp src/FileDialogUtil.cpp src/FileLoad.cpp src/FileLoadPool.cpp src/image_data.cpp src/IniFileCache.cpp src/LanguageManager.cpp src/language_mapping.cpp src/LineOrder.cpp src/ListCodec.cpp src/lua/lapi.c src/lua/lauxlib.c src/lua/lbaselib.c src/lua/lcode.c src/lua/lcorolib.c src/lua/lctype.c src/lua/ldblib.c src/lua/ldebug.c src/lua/ldo.c src/lua/ldump.c src/lua/lfunc.c src/lua/lgc.c src/lua/linit.c src/lua/liolib.c src/lua/llex.c src/lua/lmathlib.c src/lua/lmem.c src/lua/loadlib.c src/lua/lobject.c src/lua/lopcodes.c src/lua/loslib.c src/lua/lparser.c src/lua/lstate.c src/lua/lstring.c src/lua/lstrlib.c src/lua/ltable.c src/lua/ltablib.c src/lua/ltm.c src/lua/lundump.c src/lua/lutf8lib.c src/lua/lvm.c src/lua/lzio.c src/MultiReplaceConfigDialog.cpp src/MultiReplace.cpp src/MultiReplacePanel_BatchUI.cpp src/MultiReplacePanel.cpp src/MultiReplacePanel_FlowTabs.cpp src/MultiReplacePanel_FormulaDebug.cpp src/NppStyleKit.cpp src/NumericToken.cpp src/OnePassHits.cpp src/PluginDefinition.cpp src/ResultDock.cpp src/SelectionFrame.cpp src/StaticDialog/StaticDialog.cpp src/StringUtils.cpp src/TabStripLayout.cpp src/TandemDock.cpp src/UndoRedoManager.cpp 
	RC src/MultiReplace.rc src/StaticDialog/resource.rc)
target_include_directories(MultiReplace PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/src/StaticDialog"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/engine" "${CMAKE_CURRENT_SOURCE_DIR}/src/exprtk" "${CMAKE_CURRENT_SOURCE_DIR}/src/exprtk/third_party"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/lua")
set_target_properties(MultiReplace PROPERTIES CXX_STANDARD 20)
# Lua: the POSIX functions of its os and io libraries
target_compile_definitions(MultiReplace PRIVATE LUA_USE_POSIX)
# the translations of the dialog and the help of the formulas, next to the plugin like on Windows
foreach(_file languages.ini help_formula_support_dark.html help_formula_support_light.html)
	configure_file("${CMAKE_CURRENT_SOURCE_DIR}/${_file}" "${CMAKE_BINARY_DIR}/lib/linuxpad++/plugins/MultiReplace/${_file}" COPYONLY)
	install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/${_file}" DESTINATION "lib/linuxpad++/plugins/MultiReplace")
endforeach()
install(FILES license.txt DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/linuxpad++/plugins/MultiReplace")
